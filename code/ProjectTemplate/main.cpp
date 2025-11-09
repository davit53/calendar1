#include <QApplication>
#include "calendarview.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    CalendarView window;
    //give the window a size, name, and show
    window.setWindowTitle("Smart Scheduler");
    window.resize(400, 300);
    window.show();

    return app.exec();
}
