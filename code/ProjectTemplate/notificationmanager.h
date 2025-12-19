#ifndef NOTIFICATIONMANAGER_H
#define NOTIFICATIONMANAGER_H

#include <QVector>
#include "notification.h"

//notification manager using singleton pattern to schedule and send
class NotificationManager
{
public:
    //returns the instance of notification manager
    static NotificationManager& instance();

    //disabling copy construction and assignment for singleton
    NotificationManager(const NotificationManager&) = delete;
    NotificationManager& operator=(const NotificationManager&) = delete;


    void schedule(const Notification& n);
    void removeByTaskId(int taskId);
    int process(); //sends notifications
    QVector<QString> getPendingNotificationMessages() const;

private:
    //private constructor and QVector to store notifications
    NotificationManager() = default;
    QVector<Notification> m_notifications;
};


#endif // NOTIFICATIONMANAGER_H
