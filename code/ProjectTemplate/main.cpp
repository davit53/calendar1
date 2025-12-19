#include <QApplication>
#include <QTimer>
#include "calendarview.h"
#include "taskmanager.h"
#include "autosaver.h"
#include "notificationmanager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    //create the TaskManager (Observable)
    TaskManager *manager = new TaskManager();

    //running load and save for past and future use
    manager->load();
    AutoSaver autoSaver(manager);

    //pass TaskManager into CalendarView, which is observer so we keep ui updated
    CalendarView window(manager);

    //showing our app window
    window.setWindowTitle("Smart Scheduler");
    window.resize(800, 500);
    window.show();

    //logic for timer to update notifications
    QTimer* notifTimer = new QTimer(&window);
    QObject::connect(notifTimer, &QTimer::timeout, []()
    {
        NotificationManager::instance().process();
    });
    notifTimer->start(5000);

    return app.exec();
}
