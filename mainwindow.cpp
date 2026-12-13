#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QHostAddress>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QCloseEvent>
#include <QCoreApplication>
#include <QFont>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("本地服务器创建器");
    initWinUI3Style();

    m_server = new QTcpServer(this);

    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0);
    ui->progressBar->setFormat("准备就绪");

    ui->radioLocalhost->setChecked(true);
    connect(ui->radioLocalhost, &QRadioButton::clicked, this, &MainWindow::syncMode);
    connect(ui->radioIP, &QRadioButton::clicked, this, &MainWindow::syncMode);
    syncMode();

    connect(m_server, &QTcpServer::newConnection, this, &MainWindow::handleNewConnection);
}

void MainWindow::initWinUI3Style()
{
    QFont font("Microsoft YaHei UI", 9);
    qApp->setFont(font);

    qApp->setStyleSheet(R"(
QMainWindow { background-color: #f8f9fa; }
QPushButton {
    background-color: #fff;
    border: 1px solid #d1d1d1;
    border-radius: 6px;
    padding: 6px 14px;
}
QPushButton:hover { background-color: #f3f3f3; }
QPushButton:pressed { background-color: #e0e0e0; }
QLineEdit {
    border: 1px solid #d1d1d1;
    border-radius: 6px;
    padding: 6px 10px;
    background-color: #fff;
}
QLineEdit:focus { border: 1px solid #005fb8; }
QProgressBar {
    border: none;
    border-radius: 6px;
    background-color: #e0e0e0;
    text-align: center;
}
QProgressBar::chunk {
    border-radius: 6px;
    background-color: #0078d4;
}
QMenu {
    background-color: #fff;
    border: 1px solid #d1d1d1;
    border-radius: 6px;
    padding: 4px;
}
QMenu::item {
    padding: 6px 16px;
    border-radius: 4px;
}
QMenu::item:selected { background-color: #e0e0e0; }
)");
}

void MainWindow::syncMode()
{
    bool local = ui->radioLocalhost->isChecked();
    ui->editPortLocal->setEnabled(local);
    ui->editPathLocal->setEnabled(local);
    ui->btnBrowseLocal->setEnabled(local);

    ui->editPortIP->setEnabled(!local);
    ui->editIPCustom->setEnabled(!local);
    ui->editPathIP->setEnabled(!local);
    ui->btnBrowseIP->setEnabled(!local);
}

MainWindow::~MainWindow()
{
    stopServer();
    delete ui;
}

void MainWindow::on_btnBrowseLocal_clicked()
{
    QString path = QFileDialog::getExistingDirectory(this, "选择网站根目录");
    if (!path.isEmpty()) ui->editPathLocal->setText(path);
}

void MainWindow::on_btnBrowseIP_clicked()
{
    QString path = QFileDialog::getExistingDirectory(this, "选择网站根目录");
    if (!path.isEmpty()) ui->editPathIP->setText(path);
}

bool MainWindow::isValid127IP(const QString &ip)
{
    if (ip == "127.0.0.0" || ip == "127.255.255.255")
        return false;
    if (!ip.startsWith("127."))
        return false;

    QHostAddress addr(ip);
    return addr.protocol() == QAbstractSocket::IPv4Protocol;
}

void MainWindow::stopServer()
{
    m_server->close();
    for (auto c : m_server->children()) {
        QTcpSocket *s = qobject_cast<QTcpSocket*>(c);
        if (s) { s->abort(); s->deleteLater(); }
    }

    ui->btnCreate->setText("启动服务");
    ui->progressBar->setValue(0);
    ui->progressBar->setFormat("已停止");
    QCoreApplication::processEvents();
}

void MainWindow::startServer()
{
    stopServer();
    bool local = ui->radioLocalhost->isChecked();
    bool ok;
    int port;
    QString path;

    if (local) {
        port = ui->editPortLocal->text().toInt(&ok);
        path = ui->editPathLocal->text();
    } else {
        port = ui->editPortIP->text().toInt(&ok);
        path = ui->editPathIP->text();
    }

    if (!ok || port < 1 || port > 65535) {
        ui->progressBar->setFormat("端口无效");
        return;
    }
    if (!QDir(path).exists()) {
        ui->progressBar->setFormat("目录不存在");
        return;
    }

    QHostAddress addr;
    QString full;

    if (local) {
        addr = QHostAddress::LocalHost;
        full = "localhost:" + QString::number(port);
    } else {
        QString ip = ui->editIPCustom->text().trimmed();
        if (!isValid127IP(ip)) {
            QMessageBox::warning(this, "错误", "无效IP！\n仅允许 127.x.x.x\n禁止：127.0.0.0 / 127.255.255.255");
            ui->progressBar->setFormat("IP非法");
            return;
        }
        addr = QHostAddress(ip);
        full = ip + ":" + QString::number(port);
    }

    if (m_server->listen(addr, port)) {
        m_rootPath = path;
        ui->btnCreate->setText("停止服务");
        ui->progressBar->setValue(80);
        ui->progressBar->setFormat(full + " 运行中");
        QMessageBox::information(this, "成功", "访问地址：\nhttp://" + full);
        QDesktopServices::openUrl(QUrl("http://" + full));
    }
}

void MainWindow::on_btnCreate_clicked()
{
    m_server->isListening() ? stopServer() : startServer();
}

void MainWindow::handleNewConnection()
{
    QTcpSocket *s = m_server->nextPendingConnection();
    connect(s, &QTcpSocket::readyRead, this, [=]() {
        QByteArray req = s->readAll();
        QStringList p = QString(req).split(" ");
        if (p.size() < 2) { s->close(); return; }

        QString file = m_rootPath + (p[1] == "/" ? "/index.html" : p[1]);
        if (QFile::exists(file)) {
            QFile f(file);
            if (!f.open(QIODevice::ReadOnly)) { s->close(); return; }
            QByteArray d = f.readAll();
            s->write("HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: " + QByteArray::number(d.size()) + "\r\n\r\n");
            s->write(d);
        } else {
            s->write("HTTP/1.1 404 Not Found\r\n\r\n404 Not Found");
        }
        s->close();
        if (m_server->isListening()) ui->progressBar->setValue(100);
    });
    connect(s, &QTcpSocket::disconnected, s, &QTcpSocket::deleteLater);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_server->isListening()) {
        auto r = QMessageBox::question(this, "提示", "服务器正在运行！\n确定退出？");
        if (r == QMessageBox::Yes) {
            stopServer();
            event->accept();
        } else {
            event->ignore();
        }
    }
}