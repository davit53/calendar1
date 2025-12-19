#ifndef NOTIFICATIONWINDOW_H
#define NOTIFICATIONWINDOW_H

#include <QDialog>
#include <QListWidget>

//displaying notificaitons to user through window
class NotificationWindow : public QDialog
{
    Q_OBJECT
public:
    explicit NotificationWindow(QWidget* parent = nullptr);
    void refresh();

private:
    QListWidget* list;
};

#endif // NOTIFICATIONWINDOW_H
