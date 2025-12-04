#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <vector>
#include "taskviewfactory.h"
#include "observable.h"
#include <QString>
#include <QDate>

class TaskManager : public Observable
{
public:

    //Create enums for priority and status variables for tasksinstead,
    enum class Status {Uninitiated, InProgress, Done, CreationHold};
    enum class Prio {Low, Medium, High, CreationHold};

    struct Task
    {
        QString title;
        QString description;
        QDate deadlineDate;
        Status status;
        Prio priority;
        QDate taskDateOnCalendar;
        int id;
    };

    TaskManager()
    {
        nextId = 1;
    }

    void addTask(const QString title, const QString description, QDate deadlineDate = QDate(), Status status = Status::CreationHold, Prio priority = Prio::CreationHold, QDate taskDateOnCalendar = QDate())
    {

        //create a new task
        Task newTask = Task{title, description, deadlineDate, status, priority, taskDateOnCalendar, nextId++};

        tasks.push_back(newTask);
        notifyObservers();        //notifies CalendarView + TaskView
    }

    const std::vector<Task>& getTasks() const
    {
        return tasks;
    }

private:
    std::vector<Task> tasks;
    int nextId;
};

#endif // TASKMANAGER_H
