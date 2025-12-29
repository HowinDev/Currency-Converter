#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include<QSize>
#include<QPalette>
#include<QComboBox>
#include"jsoncon.h"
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
#include<QDebug>
JsonCon::JsonCon()
{
    run=true;
    networManager = new QNetworkAccessManager;
    networManager->get(QNetworkRequest(QUrl("https://www.cbr-xml-daily.ru/daily_json.js")));
    connect(networManager,&QNetworkAccessManager::finished,this,&JsonCon::WriteAll);




}
bool JsonCon::R()
{
    return run;
}

void JsonCon::WriteAll(QNetworkReply *reply)
{
    if (!reply) return;

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QString filePath = QCoreApplication::applicationDirPath() + "/val.json";
        QFile file(filePath);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(data);
            file.close();
            run = true;
        } else {
            run = false;
        }
    } else {
        run = false;
        qDebug() << "Ошибка сети:" << reply->errorString();
    }

    reply->deleteLater();
}

double JsonCon::ReadAll(QString m_val)
{
    QString filePath = QCoreApplication::applicationDirPath() + "/val.json";
    QFile file(filePath);
    file.open(QIODevice::ReadOnly);
    QByteArray jsonData = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);



    QJsonObject root = doc.object();
    QJsonObject valute = root["Valute"].toObject();
    QJsonObject coren=valute[m_val].toObject();
    double nomin=coren["Nominal"].toDouble();
    double Val=coren["Value"].toDouble();

    double res=Val/nomin;
    return res;
    qDebug() << root.keys();



    file.close();
}

















// double JsonCon::ReadAll(QNetworkReply *reply)
// {
//     QFile file("C:\\Qt\\Project\\Number\\val.json");
//     file.open(QIODevice::ReadOnly);
//     QByteArray jsonData = file.readAll();
//     QJsonDocument doc = QJsonDocument::fromJson(jsonData);
//     reply->deleteLater();


//     QJsonObject root = doc.object();
//     QJsonArray valute = root["Valute"].toArray();
//     QJsonObject coren=valute[m_val].toObject();
//     double nomin=coren["Nominal"].toDouble();
//     double Val=coren["Value"].toDouble();

//     double res=Val/nomin;
//     return res;
//     qDebug() << root.keys();



//     file.close();
// }
