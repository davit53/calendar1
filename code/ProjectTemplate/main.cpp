#include <QApplication>
#include "calendarview.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    CalendarView window;
    window.resize(400, 300);  // optional size
    window.show();            // show the widget

    return app.exec();        // start the Qt event loop
}
