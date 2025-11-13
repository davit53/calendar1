#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <vector>
#include "taskviewfactory.h"
#include "observable.h"

class TaskManager : public Observable
{
public:
    TaskManager() = default;

    void addTask(const QString &title) {
        tasks.push_back(title);
        notifyObservers();        //notifies CalendarView + TaskView
    }

    const std::vector<QString>& getTasks() const {
        return tasks;
    }

private:
    std::vector<QString> tasks;
};

#endif // TASKMANAGER_H
