// ============== deadline_manager.cpp ==============
#include "deadline_manager.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDebug>

DeadlineManager::DeadlineManager(QObject *parent) : QObject(parent)
{
    // 数据文件保存在应用程序当前目录（便于Windows下携带）
    m_dataFilePath = "deadlines.json";
    loadFromFile();
}

DeadlineManager::~DeadlineManager()
{
    saveToFile();
}

void DeadlineManager::addDeadline(const QString &description, const QDateTime &deadline)
{
    Deadline newDeadline(description, deadline);
    m_deadlines.append(newDeadline);
    saveToFile();
}

bool DeadlineManager::removeDeadline(const QString &id)
{
    for (int i = 0; i < m_deadlines.size(); ++i) {
        if (m_deadlines[i].id == id) {
            m_deadlines.removeAt(i);
            saveToFile();
            return true;
        }
    }
    return false;
}

bool DeadlineManager::updateDeadline(const QString &id, const QString &newDescription, const QDateTime &newDeadline)
{
    for (Deadline &d : m_deadlines) {
        if (d.id == id) {
            d.description = newDescription;
            d.deadlineDateTime = newDeadline;
            saveToFile();
            return true;
        }
    }
    return false;
}

qint64 DeadlineManager::remainingSeconds(const Deadline &d, const QDateTime &currentTime) const
{
    return currentTime.secsTo(d.deadlineDateTime);
}

bool DeadlineManager::compareByRemainingTime(const Deadline &a, const Deadline &b, const QDateTime &current)
{
    qint64 secsA = current.secsTo(a.deadlineDateTime);
    qint64 secsB = current.secsTo(b.deadlineDateTime);
    return secsA < secsB;  // 升序，越紧急越靠前
}

QList<Deadline> DeadlineManager::getSortedDeadlines(const QDateTime &currentTime) const
{
    QList<Deadline> sorted = m_deadlines;
    std::sort(sorted.begin(), sorted.end(), [this, &currentTime](const Deadline &a, const Deadline &b) {
        return compareByRemainingTime(a, b, currentTime);
    });
    return sorted;
}

void DeadlineManager::loadFromFile()
{
    QFile file(m_dataFilePath);
    if (!file.exists()) return;
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "无法打开数据文件进行读取:" << file.errorString();
        return;
    }
    
    QByteArray data = file.readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) return;
    
    QJsonArray array = doc.array();
    m_deadlines.clear();
    for (const QJsonValue &val : array) {
        QJsonObject obj = val.toObject();
        Deadline d;
        d.id = obj["id"].toString();
        d.description = obj["description"].toString();
        qint64 timestamp = obj["deadlineTimestamp"].toVariant().toLongLong();
        d.deadlineDateTime = QDateTime::fromSecsSinceEpoch(timestamp);
        if (!d.id.isEmpty() && !d.description.isEmpty() && d.deadlineDateTime.isValid()) {
            m_deadlines.append(d);
        }
    }
}

void DeadlineManager::saveToFile() const
{
    QFile file(m_dataFilePath);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "无法保存数据文件:" << file.errorString();
        return;
    }
    
    QJsonArray array;
    for (const Deadline &d : m_deadlines) {
        QJsonObject obj;
        obj["id"] = d.id;
        obj["description"] = d.description;
        obj["deadlineTimestamp"] = qint64(d.deadlineDateTime.toSecsSinceEpoch());
        array.append(obj);
    }
    
    QJsonDocument doc(array);
    file.write(doc.toJson());
}