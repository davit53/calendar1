#include <QApplication>
#include "calendarview.h"
#include "taskmanager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Create the TaskManager (Observable)
    TaskManager *manager = new TaskManager();

    // Pass TaskManager into CalendarView (Observer)
    CalendarView window(manager);

    window.setWindowTitle("Smart Scheduler");
    window.resize(400, 300);
    window.show();

    return app.exec();
}
