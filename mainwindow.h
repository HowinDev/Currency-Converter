#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QtNetwork/QNetworkAccessManager>
#include"jsoncon.h"
#include<QLabel>
#include<QTimer>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
public slots:


private slots:

    void on_conversion_clicked();

    void on_swap_clicked();

    void on_exit_clicked();
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void TimeSloth();
    void fullScreen();


protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    Ui::MainWindow *ui;
    QPoint m_dragPos;
    bool m_dragging = false;
    JsonCon json;
    QLabel *update;
    QTimer *timer;
    int touch;
    int t;


};
#endif // MAINWINDOW_H
