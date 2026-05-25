#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QTcpSocket>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void on_btnBrowseLocal_clicked();
    void on_btnBrowseIP_clicked();
    void on_btnCreate_clicked();
    void syncMode();
    void handleNewConnection();

private:
    Ui::MainWindow *ui;
    QTcpServer *m_server;
    QString m_rootPath;

    void startServer();
    void stopServer();
    bool isValid127IP(const QString &ip);
    void initWinUI3Style();
};

#endif // MAINWINDOW_H