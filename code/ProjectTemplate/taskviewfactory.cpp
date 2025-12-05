#include "taskviewfactory.h"
#include "taskview.h"
#include "taskmanager.h"

TaskView* taskViewFactory::create(TaskManager* manager, int taskId, const QString title, const QString description)
{

    //can use this class to create diff types of tasks

    return new TaskView(manager, taskId, title, description);

}
