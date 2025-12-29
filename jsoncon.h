#ifndef JSONCON_H
#define JSONCON_H
#include<QNetworkAccessManager>
#include<QNetworkReply>
#include "./ui_mainwindow.h"
#include<QObject>

class JsonCon: public QObject
{
    Q_OBJECT
public:
    bool run;
    bool R();
    void WriteAll(QNetworkReply *reply);
    double ReadAll(QString m_val);
    JsonCon();
private:
    QNetworkAccessManager *networManager;
    QString m_val;

signals:
    void updateFinished(bool success);
};

#endif // JSONCON_H
