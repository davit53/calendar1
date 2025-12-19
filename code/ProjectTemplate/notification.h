#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include <QString>
#include <QDateTime>

class Notification
{
public:
    //constructor for notification with all details needed
    Notification(int taskId, const QString& title, const QString& message, const QDateTime& triggerAt)
        : m_taskId(taskId), m_title(title), m_message(message), m_triggerAt(triggerAt), m_triggered(false) {}

    //returns id of the tak
    int taskId() const
    {
        return m_taskId;
    }

    //checks time if its time to send notification
    bool isDue(const QDateTime& now) const
    {
        return m_triggered == false && m_triggerAt.isValid() && m_triggerAt <= now;
    }

    //after triggering mark as triggered
    void markTriggered()
    {
        m_triggered = true;
    }

    //return title of noti
    QString title() const
    {
        return m_title;
    }

    //return message of the noti
    QString message() const
    {
        return m_message;
    }

//data storing state of notification
private:
    int m_taskId;
    QString m_title;
    QString m_message;
    QDateTime m_triggerAt;
    bool m_triggered;
};

#endif // NOTIFICATION_H
