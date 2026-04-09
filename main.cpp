#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTimer>
#include "MyObjectManager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    MyObjectManager manager;

    for (int i = 1; i <= 10; ++i) {
        QObject* obj = new QObject();
        obj->setObjectName(QString("Object_%1").arg(i));
        if(i <= 3)
        {
            manager.addAndTrack(obj);
        }

        else
        {
            manager.addOnlyToOriginal(obj);
        }
    }

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("manager", &manager);
    const QUrl url(QStringLiteral("qrc:/main.qml"));
    engine.load(url);

    // After 3 seconds, add a 4th object to both lists
    // QTimer::singleShot(3000, [&manager]() {
    //     qDebug() << "C++ is adding a new object behind the scenes...";
    //     QObject* newObj = new QObject();
    //     newObj->setObjectName("NewObject");
    //     manager.addAndTrack(newObj);
    // });

    // // After 6 seconds, delete the first object in the list
    // QTimer::singleShot(6000, [&manager]() {
    //     qDebug() << "C++ is deleting Object_1 behind the scenes...";
    //     manager.deleteFromOriginal(0);
    // });

    return app.exec();
}