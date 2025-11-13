#include "taskviewfactory.h"
#include "taskview.h"

TaskView* taskViewFactory::create(const QString title)
{

    //can use this class to create diff types of tasks

    return new TaskView(title, nullptr);

}
