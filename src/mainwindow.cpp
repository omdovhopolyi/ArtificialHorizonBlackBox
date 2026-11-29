#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QVBoxLayout>
#include <QFileDialog>
#include <QSerialPortInfo>
#include <QSerialPortInfo>

#include "appconfig.h"
#include "datapoint.h"

MainWindow::MainWindow(const ah::AppConfig* config, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , _config(config)
{
    Q_ASSERT(_config);

    ui->setupUi(this);

    InitSeries();
    InitGraphicsView();
    InitPortsCombobox();
    UpdateConnectionLabel(false);

    connect(ui->StartSessonButton, &QPushButton::released, this, &MainWindow::OnStartSessionClicked);
    connect(ui->StopSessionButton, &QPushButton::released, this, &MainWindow::OnStopSessionClicked);
    connect(ui->RunSessionButton, &QPushButton::released, this, &MainWindow::OnRunSessionClicked);
    connect(ui->ChooseFileButton, &QPushButton::released, this, &MainWindow::OnSessionSelectorClicked);
    connect(ui->PortsRefresh, &QPushButton::clicked, this, &MainWindow::OnRefreshPorts);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::OnNewPoint(ah::DataPoint point)
{
    UpdateChart(point);
    UpdateGraphicsView(point);
}

void MainWindow::OnDataReset()
{
    ClearChart();
}

void MainWindow::OnConnectionStateChanged(bool state)
{
    UpdateConnectionLabel(state);
}

void MainWindow::InitSeries()
{
    _pitchSeries = new QLineSeries();
    _pitchSeries->setName(_config->GetPitchSeriesName());

    _rollSeries = new QLineSeries();
    _rollSeries->setName(_config->GetRollSeriesName());

    _chart = new QChart();
    _chart->addSeries(_pitchSeries);
    _chart->addSeries(_rollSeries);

    _axisX = new QValueAxis();
    _axisX->setRange(0, _config->GetTimeRange());
    _axisX->setTitleText(_config->GetTimeAxisName());

    _axisY = new QValueAxis();
    _axisY->setRange(_config->GetValueMin(), _config->GetValueMax());
    _axisY->setTitleText(_config->GetValueAxisName());

    _chart->addAxis(_axisX, Qt::AlignBottom);
    _chart->addAxis(_axisY, Qt::AlignLeft);

    _pitchSeries->attachAxis(_axisX);
    _pitchSeries->attachAxis(_axisY);

    _rollSeries->attachAxis(_axisX);
    _rollSeries->attachAxis(_axisY);

    _chartView = new QChartView(_chart);
    _chartView->setRenderHint(QPainter::Antialiasing);

    ui->ChartLayout->addWidget(_chartView);
}

void MainWindow::InitGraphicsView()
{
    auto scene = new QGraphicsScene(this);

    _artificialHorizonPixmap = scene->addPixmap(QPixmap(":/images/assets/" + _config->GetHorizonBackgroundDynamic()));
    const auto center = _artificialHorizonPixmap->boundingRect().center();
    _artificialHorizonPixmap->setTransformOriginPoint(center);

    auto targetPixmap = scene->addPixmap(QPixmap(":/images/assets/" + _config->GetHorizonTarget()));
    const auto targetPixmapRect = targetPixmap->boundingRect();
    targetPixmap->setPos(
        center.x() - targetPixmapRect.width() / 2.f,
        center.y() - targetPixmapRect.height() / 2.f);

    ui->ArtificialHorizonView->setScene(scene);
}

void MainWindow::InitPortsCombobox()
{
    ui->PortsCombobox->clear();

    const auto ports = QSerialPortInfo::availablePorts();

    for (const auto& port : ports) {
        ui->PortsCombobox->addItem(port.portName());
    }
}

void MainWindow::UpdateChart(const ah::DataPoint &point)
{
    const auto rangeMax =_axisX->max();
    const bool needMoveTimeRange = (_pitchSeries->count() > 0 && point.timestamp >= rangeMax);

    if (needMoveTimeRange) {
        const int rangePage = static_cast<int>(point.timestamp / _config->GetTimeRange());
        const float newRangeMin = static_cast<float>(_config->GetTimeRange() * rangePage);
        _axisX->setRange(newRangeMin, newRangeMin + _config->GetTimeRange());

        _pitchSeries->clear();
        _rollSeries->clear();
    }

    _pitchSeries->append(point.timestamp, point.pitch);
    _rollSeries->append(point.timestamp, point.roll);
}

void MainWindow::UpdateGraphicsView(const ah::DataPoint &point)
{
    const float pitchClamped = std::clamp(point.pitch, -_config->GetMaxPitch(), _config->GetMaxPitch());
    const float pitch = (_config->PixelsPer10Degrees() * (pitchClamped / 10.f));

    auto origin =_artificialHorizonPixmap->transformOriginPoint();
    origin.setY(origin.x() - pitch);

    _artificialHorizonPixmap->setTransformOriginPoint(origin);

    _artificialHorizonPixmap->setPos({ 0.f, pitch });
    _artificialHorizonPixmap->setRotation(point.roll);
}

void MainWindow::UpdateConnectionLabel(bool isConnected)
{
    const QString labelText = (isConnected ? "Connected" : "Not connected");
    const QColor lavelColor = (isConnected ? Qt::darkGreen : Qt::darkRed);

    QPalette palette;
    palette.setColor(QPalette::WindowText, lavelColor);

    ui->ConnectionLabel->setPalette(palette);
    ui->ConnectionLabel->setText(labelText);
}

void MainWindow::OnStartSessionClicked()
{
    ClearChart();
    const QString port = ui->PortsCombobox->currentText();
    emit StartSession(port);
}

void MainWindow::OnStopSessionClicked()
{
    emit StopSession();
}

void MainWindow::OnRunSessionClicked()
{
    ClearChart();
    const QString filename = ui->FileNameView->text();
    emit RunSession(filename);
}

void MainWindow::OnSessionSelectorClicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Select session");
    if (!filePath.isEmpty()) {
        QString filename = QFileInfo(filePath).fileName();
        ui->FileNameView->setText(filename);
    }
}

void MainWindow::OnRefreshPorts()
{
    InitPortsCombobox();
}

void MainWindow::ClearChart()
{
    _pitchSeries->clear();
    _rollSeries->clear();

    _axisX->setRange(0.f, _config->GetTimeRange());
}
