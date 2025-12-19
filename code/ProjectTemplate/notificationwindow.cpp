#include "notificationwindow.h"
#include <QVBoxLayout>
#include <QPushButton>
#include "notificationmanager.h"

NotificationWindow::NotificationWindow(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("Scheduled Notifications");
    resize(300, 250);

    //vertical layout and list to display noti
    QVBoxLayout* layout = new QVBoxLayout(this);
    list = new QListWidget(this);

    //buttons and adding widgets
    QPushButton* closeBtn = new QPushButton("Close", this);
    layout->addWidget(list);
    layout->addWidget(closeBtn);

    //get pending notifications
    const auto notifications = NotificationManager::instance().getPendingNotificationMessages();

    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    refresh();
}

//refresh the data to make sure window displays correct data
void NotificationWindow::refresh()
{
    list->clear();
    const auto notifications = NotificationManager::instance().getPendingNotificationMessages();

    if (notifications.isEmpty()) {
        list->addItem("No scheduled notifications.");
    } else {
        for (const auto& msg : notifications) {
            list->addItem(msg);
        }
    }
}
