#ifndef MYOBJECTMANAGER_H
#define MYOBJECTMANAGER_H

#include <QObject>
#include <QList>
#include <QPointer>
#include <QDebug>

class MyObjectManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QList<QObject*> originalObjects READ originalObjects NOTIFY originalObjectsChanged)
    Q_PROPERTY(QList<QObject*> trackedObjects READ trackedObjects NOTIFY trackedObjectsChanged)

public:
    explicit MyObjectManager(QObject *parent = nullptr);
    ~MyObjectManager();

    void addAndTrack(QObject* obj);

    Q_INVOKABLE void addObject(QString Name);

    void addOnlyToOriginal(QObject* obj);

    Q_INVOKABLE void deleteFromOriginal(int index);
    Q_INVOKABLE void changeNameInList1(int index, const QString& newName);

    Q_INVOKABLE void printStatus();
    QList<QObject*> originalObjects() const;

    QList<QObject*> trackedObjects() const;

signals:
    void trackedObjectsChanged();
    void originalObjectsChanged();

private:
    QList<QObject*> m_list1;
    QList<QPointer<QObject>> m_list2;
};

#endif