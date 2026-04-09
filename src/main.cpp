#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QCheckBox>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QMessageBox>

class ServicesPreflet : public QMainWindow
{
    Q_OBJECT

public:
    ServicesPreflet(QWidget *parent = nullptr);
    ~ServicesPreflet();

private slots:
    void onServiceToggled(bool enabled);
    void onConfigureClicked();
    void onStartClicked();
    void onStopClicked();
    void onRestartClicked();

private:
    void setupUI();
    void populateServices();
    void updateServiceStatus();
    
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QListWidget *servicesList;
    QGroupBox *statusGroup;
    QLabel *statusLabel;
    QLabel *autostartLabel;
    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *restartButton;
};

ServicesPreflet::ServicesPreflet(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    populateServices();
}

ServicesPreflet::~ServicesPreflet()
{
}

void ServicesPreflet::setupUI()
{
    setWindowTitle("Services Preflet");
    setMinimumSize(500, 400);
    
    centralWidget = new QWidget;
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    
    // Services list
    QLabel *servicesLabel = new QLabel("Available Services:");
    mainLayout->addWidget(servicesLabel);
    
    servicesList = new QListWidget;
    mainLayout->addWidget(servicesList);
    
    // Status group
    statusGroup = new QGroupBox("Service Status");
    QVBoxLayout *statusLayout = new QVBoxLayout(statusGroup);
    
    statusLabel = new QLabel("Status: Not selected");
    autostartLabel = new QLabel("Auto-start: Unknown");
    statusLayout->addWidget(statusLabel);
    statusLayout->addWidget(autostartLabel);
    
    // Control buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    startButton = new QPushButton("Start");
    stopButton = new QPushButton("Stop");
    restartButton = new QPushButton("Restart");
    
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(stopButton);
    buttonLayout->addWidget(restartButton);
    statusLayout->addLayout(buttonLayout);
    
    mainLayout->addWidget(statusGroup);
    
    // Connect signals
    connect(startButton, &QPushButton::clicked, this, &ServicesPreflet::onStartClicked);
    connect(stopButton, &QPushButton::clicked, this, &ServicesPreflet::onStopClicked);
    connect(restartButton, &QPushButton::clicked, this, &ServicesPreflet::onRestartClicked);
}

void ServicesPreflet::populateServices()
{
    // TODO: Implement service discovery via systemd
    // For now, add some placeholder services
    QStringList services = {"SSH Server", "HTTP Server", "FTP Server", "Samba Server"};
    
    for (const QString &service : services) {
        QListWidgetItem *item = new QListWidgetItem(servicesList);
        QWidget *itemWidget = new QWidget;
        QHBoxLayout *itemLayout = new QHBoxLayout(itemWidget);
        
        QCheckBox *checkbox = new QCheckBox(service);
        QPushButton *configButton = new QPushButton("Configure");
        QPushButton *helpButton = new QPushButton("?");
        
        configButton->setMaximumWidth(80);
        helpButton->setMaximumWidth(30);
        
        itemLayout->addWidget(checkbox);
        itemLayout->addStretch();
        itemLayout->addWidget(configButton);
        itemLayout->addWidget(helpButton);
        
        item->setSizeHint(itemWidget->sizeHint());
        servicesList->setItemWidget(item, itemWidget);
        
        connect(checkbox, &QCheckBox::toggled, this, &ServicesPreflet::onServiceToggled);
        connect(configButton, &QPushButton::clicked, this, &ServicesPreflet::onConfigureClicked);
    }
}

void ServicesPreflet::onServiceToggled(bool enabled)
{
    // TODO: Implement service enable/disable
    QCheckBox *checkbox = qobject_cast<QCheckBox*>(sender());
    if (checkbox) {
        QString message = QString("Service %1 %2")
                         .arg(checkbox->text())
                         .arg(enabled ? "enabled" : "disabled");
        statusLabel->setText(message);
    }
}

void ServicesPreflet::onConfigureClicked()
{
    QMessageBox::information(this, "Configure", "Service configuration dialog would open here.");
}

void ServicesPreflet::onStartClicked()
{
    QMessageBox::information(this, "Start Service", "Service would be started here.");
}

void ServicesPreflet::onStopClicked()
{
    QMessageBox::information(this, "Stop Service", "Service would be stopped here.");
}

void ServicesPreflet::onRestartClicked()
{
    QMessageBox::information(this, "Restart Service", "Service would be restarted here.");
}

void ServicesPreflet::updateServiceStatus()
{
    // TODO: Implement real status checking
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    ServicesPreflet window;
    window.show();
    
    return app.exec();
}

#include "main.moc"