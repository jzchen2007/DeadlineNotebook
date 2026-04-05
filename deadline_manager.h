// ============== deadline_manager.h ==============
#ifndef DEADLINE_MANAGER_H
#define DEADLINE_MANAGER_H

#include <QObject>
#include <QDateTime>
#include <QList>
#include <QUuid>

struct Deadline {
    QString id;
    QString description;
    QDateTime deadlineDateTime;

    Deadline() : id(QUuid::createUuid().toString()) {}
    Deadline(const QString &desc, const QDateTime &dt)
        : id(QUuid::createUuid().toString()), description(desc), deadlineDateTime(dt) {}
};

class DeadlineManager : public QObject
{
    Q_OBJECT
public:
    explicit DeadlineManager(QObject *parent = nullptr);
    ~DeadlineManager();

    // 数据操作
    void addDeadline(const QString &description, const QDateTime &deadline);
    bool removeDeadline(const QString &id);
    bool updateDeadline(const QString &id, const QString &newDescription, const QDateTime &newDeadline);
    
    // 获取排序后的列表（根据当前时间，剩余时间升序）
    QList<Deadline> getSortedDeadlines(const QDateTime &currentTime) const;
    
    // 持久化
    void loadFromFile();
    void saveToFile() const;
    
    int size() const { return m_deadlines.size(); }

private:
    QList<Deadline> m_deadlines;
    QString m_dataFilePath;
    
    qint64 remainingSeconds(const Deadline &d, const QDateTime &currentTime) const;
    static bool compareByRemainingTime(const Deadline &a, const Deadline &b, const QDateTime &current);
};

#endif // DEADLINE_MANAGER_H