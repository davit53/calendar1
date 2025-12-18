#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <vector>
#include "taskviewfactory.h"
#include "observable.h"
#include <QString>
#include <QDate>

#include <QFile>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStandardPaths>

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

        //getter for id
        int getId() const
        {

            return id;

        }

    };

    //constructor
    TaskManager()
    {
        nextId = 1;
    }

    //this function handles task creation
    void addTask(const QString title, const QString description, QDate deadlineDate = QDate(), Status status = Status::CreationHold, Prio priority = Prio::CreationHold, QDate taskDateOnCalendar = QDate())
    {

        //create a new task
        Task newTask = Task{title, description, deadlineDate, status, priority, taskDateOnCalendar, nextId++};

        tasks.push_back(newTask);
        notifyObservers();        //notifies CalendarView + TaskView
    }

    //this fcuntion handles task delition
    void deleteTask(int id)
    {

        //make a varibale for the list of tasks we want to keep
        std::vector<Task> listToKeep;

        //loop thorugh all task list and keep the ones which id != id we user wants to remove
        for(const Task& tempTask : tasks)
        {
            if(tempTask.id != id)
            {
                listToKeep.push_back(tempTask);
            }
        }

        //replece old list with new list minus the task we deleted
        tasks = listToKeep;

        //notify the observers
        notifyObservers();

    }


    //this function handles editing a task
    void editTask(int id, const QString& newTitle, const QString& newDescription)
    {

        //loop though all tasks and find the task the user wants to edit uisng the id
        for(Task& tempTask : tasks)
        {
            if(tempTask.id == id)
            {
                tempTask.title = newTitle;
                tempTask.description = newDescription;

                //break out of loop once we find the task and change title+description;
                break;
            }
        }

        //notify the observers
        notifyObservers();

    }

    const std::vector<Task>& getTasks() const
    {
        return tasks;
    }


    //FUNCTIONS TO LOAD AND SAVE DATA FOR THE APP

    //this function will get save path so we can call it in save() to save to correct path
    QString getSavePath() const
    {
        QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

        //if empty we can initialize folder to home path and create folder
        if (folder.isEmpty() == true)
        {
            folder = QDir::homePath() + "/.smartscheduler";
        }
        QDir().mkpath(folder);
        return folder + "/tasks.json";
    }

    //function that contains the actual logic to save details to JSON
    bool save()
    {
        QString path = getSavePath();

        QJsonObject root;
        root["nextId"] = nextId;

        QJsonArray jsonArray;

        for (int i = 0; i < (int)tasks.size(); i++)
        {
            const Task& t = tasks[i];

            QJsonObject obj;

            obj["id"] = t.id;
            obj["title"] = t.title;
            obj["description"] = t.description;


            obj["deadlineDate"] = t.deadlineDate.isValid()
                ? t.deadlineDate.toString(Qt::ISODate)
                : "";

            obj["taskDateOnCalendar"] = t.taskDateOnCalendar.isValid()
                ? t.taskDateOnCalendar.toString(Qt::ISODate)
                : "";

            obj["status"] = (int)t.status;
            obj["priority"] = (int)t.priority;

            jsonArray.append(obj);
        }

        root["tasks"] = jsonArray;

        //save file to the path from getSavePath
        QSaveFile file(path);
        if (!file.open(QIODevice::WriteOnly))
        {
            return false;
        }

        QJsonDocument doc(root);
        file.write(doc.toJson(QJsonDocument::Indented));
        return file.commit();
    }

    //LOAD FUNCTION WHEN OPEN APP


private:
    std::vector<Task> tasks;
    int nextId;
};

#endif // TASKMANAGER_H
