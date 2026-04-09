#include "MyObjectManager.h"

MyObjectManager::MyObjectManager(QObject *parent) : QObject(parent) {}

MyObjectManager::~MyObjectManager() {
    qDeleteAll(m_list1);
    m_list1.clear();
}


void MyObjectManager::addAndTrack(QObject* obj) {
    m_list1.append(obj);
    m_list2.append(obj);

    connect(obj, &QObject::destroyed, this, [this, obj]() {
        m_list2.removeAll(obj);
        emit trackedObjectsChanged();
    });

    emit trackedObjectsChanged();
    emit originalObjectsChanged();
}

void MyObjectManager::addObject(QString Name)
{
    QObject* obj = new QObject();
    obj->setObjectName(Name);
    this->addOnlyToOriginal(obj);
}

void MyObjectManager::addOnlyToOriginal(QObject* obj) {
    m_list1.append(obj);
    emit originalObjectsChanged();
}

void MyObjectManager::deleteFromOriginal(int index) {
    if (index >= 0 && index < m_list1.size()) {
        QObject* obj = m_list1.takeAt(index);

        obj->deleteLater();

        emit originalObjectsChanged();
    }
}

void MyObjectManager::changeNameInList1(int index, const QString& newName) {
    if (index >= 0 && index < m_list1.size()) {
        m_list1[index]->setObjectName(newName);
        emit trackedObjectsChanged();
    }
}

void MyObjectManager::printStatus() {
    qDebug() << "--- Current Status ---";

    for(int i = 0; i < m_list1.size(); ++i) {
        qDebug() << "  L1 Index" << i
                 << "Address:" << m_list1[i]
                 << "Name:" << m_list1[i]->objectName();
    }

    for(int i = 0; i < m_list2.size(); ++i) {
        if (!m_list2[i].isNull()) {
            qDebug() << "  L2 Index" << i
                     << "Address:" << m_list2[i].data()
                     << "Name:" << m_list2[i]->objectName();
        }
    }
}

QList<QObject *> MyObjectManager::originalObjects() const
{
    return m_list1;
}

QList<QObject*> MyObjectManager::trackedObjects() const
{
    QList<QObject*> validObjects;
    for (const auto& ptr : m_list2) {
        if (!ptr.isNull()) {
            validObjects.append(ptr.data());
        }
    }
    return validObjects;
}