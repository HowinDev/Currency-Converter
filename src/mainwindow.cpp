#include "mainwindow.h"

#include "./ui_mainwindow.h"
#include<QSize>
#include<QPalette>
#include<QComboBox>
#include<QIcon>
#include<QMessageBox>
#include <QMouseEvent>
#include<QPoint>
#include<QFile>
#include<QJsonDocument>
#include<QJsonObject>
#include<QJsonValue>
#include<QJsonArray>
#include<QtNetwork/QNetworkReply>
#include<QTimer>
#include"initcombobox.h"
#include<QtNetwork/QNetworkAccessManager>
#include<QPainter>
#include<QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QTimer::singleShot(0, this, [=](){
        QPixmap pix(":/new/prefix1/back.png");
        pix = pix.scaled(ui->background->size(),
                         Qt::KeepAspectRatioByExpanding,
                         Qt::SmoothTransformation);

        QBitmap mask(ui->background->size());
        mask.fill(Qt::color0);

        QPainter p(&mask);
        p.setRenderHint(QPainter::Antialiasing);
        p.setBrush(Qt::color1);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(ui->background->rect(), 12, 12);

        ui->background->setPixmap(pix);
        ui->background->setMask(mask);
    });




    update=new QLabel(this);

    update->setAlignment(Qt::AlignCenter);
    update->move(330,75);
    update->show();
    update->setStyleSheet("background:white; color:black;border-radius: 10px;");
    update->setFixedSize(200, 40);
    touch=0;
    timer=new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::TimeSloth);

    timer->start(500);
    t=0;



    initComboBox(ui->currency_1);
    initComboBox(ui->currency_2);


    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    ui->exit->installEventFilter(this);



}

MainWindow::~MainWindow()
{
    delete ui;
}





void MainWindow::on_conversion_clicked()
{
    bool er=false;
    double res=0;
    if(ui->currency_1->currentData()=="null")
    {
        er=true;
    }
    else if(ui->currency_1->currentData()=="RUB")
    {
        res=ui->money_1->value();
    }
    else
    {
        res=ui->money_1->value()*json.ReadAll(ui->currency_1->currentData().toString());
    }
    if(ui->currency_1->currentData()=="null"&&!er)
    {
        er=true;
    }
    else if(ui->currency_2->currentData()=="RUB"&&!er)
    {
        ui->money_2->setValue(res);
    }
    else
    {
        if (!er)
        {
            ui->money_2->setValue(res/json.ReadAll(ui->currency_2->currentData().toString()));
        }
    }

    if(er)
    {
        QMessageBox::warning(this,"Ошибка","Выберите валюту");
    }



}


void MainWindow::on_swap_clicked()
{
    QString one=ui->currency_1->currentText();
    QString two=ui->currency_2->currentText();
    double m_one=ui->money_1->value();
    double m_two=ui->money_2->value();

    ui->money_1->setValue(m_two);
    ui->money_2->setValue(m_one);

    ui->currency_1->setCurrentText(two);
    ui->currency_2->setCurrentText(one);

}









void MainWindow::on_exit_clicked()
{

}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->exit) {
        if (event->type() == QEvent::Enter) {
            QIcon icon(":/new/prefix1/close_bool.png");
            ui->exit->setIcon(icon);
            return true;
        }
        else if (event->type() == QEvent::Leave) {
            QIcon icon(":/new/prefix1/close.png");
            ui->exit->setIcon(icon);
            return true;
        }
    }

    return QObject::eventFilter(watched, event);
}


void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button()==Qt::LeftButton)
    {
        QPoint p=event->pos();

        if(p.x()>=0 && p.x()<=830 && p.y()>=0 && p.y()<=35)
        {
            m_dragging = true;
            m_dragPos = event->globalPos() - frameGeometry().topLeft();
        }
    }
    event->accept();
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if(m_dragging &&(event->buttons() &Qt::LeftButton))
    {
        move(event->globalPos()-m_dragPos);
    }
    event->accept();
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    m_dragging = false;
    event->accept();
}

//Виджет обновления
void MainWindow::TimeSloth()
{
    if(t<6)
    {
        QStringList dots = {"Обновление .    ", "Обновление . .  ", "Обновление . . ."};
        update->setText(dots[touch % 3]);
        touch++;
        t++;
    }
    else if(t<12)
    {
        if(json.R())
        {
            update->setText("Курс обновлен");
            touch++;
            t++;
        }
        else if(!json.R())
        {
            update->setText("Не удалось обновить курс,конвертация будет происходит по ранее полученным данным");
            touch++;
            t++;
        }
    }
    else
    {
        update->hide();
        timer->stop();
        disconnect(timer, &QTimer::timeout, this, &MainWindow::TimeSloth);
    }


}




