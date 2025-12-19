#include "notificationmanager.h"
#include <QMessageBox>

//returns one instance of noti manager for singleton
NotificationManager& NotificationManager::instance()
{
    static NotificationManager inst;
    return inst;
}

//add new notification
void NotificationManager::schedule(const Notification& n)
{
    m_notifications.push_back(n);
}

//remove notification once task deleted or updated
void NotificationManager::removeByTaskId(int taskId)
{
    //keep notifications that dont belong to the current task and update m_notifications
    QVector<Notification> kept;
    for (const auto& n : m_notifications) {
        if (n.taskId() != taskId)
            kept.push_back(n);
    }
    m_notifications = kept;
}

//process the notifications and send if it is time
int NotificationManager::process()
{
    //get current date and time
    const QDateTime now = QDateTime::currentDateTime();
    int fired = 0;

    //iterate over and if it is due then send noti, mark triggered and increment count
    for (auto& n : m_notifications) {
        if (n.isDue(now)) {
            QMessageBox::information(nullptr, n.title(), n.message());
            n.markTriggered();
            fired++;
        }
    }
    return fired;
}

//get pending notifications for our noti window
QVector<QString> NotificationManager::getPendingNotificationMessages() const
{
    //iterate over all notifications
    QVector<QString> msgs;
    for (const auto& n : m_notifications) {
        //if it is due then we can push
        if (n.isDue(QDateTime::currentDateTime()) == false) {
            msgs.push_back(n.message());
        }
    }
    return msgs;
}
