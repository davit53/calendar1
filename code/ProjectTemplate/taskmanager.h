#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <vector>
#include "taskviewfactory.h"
#include "observable.h"
#include <QString>
#include <QDate>
#include <QDateTime>
#include <QTime>
#include "notificationmanager.h"
#include "notification.h"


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

        //schedule notifications if valid
        if (deadlineDate.isValid())
        {
            //deadline day is "due at end of day"
            QDateTime dueAt(deadlineDate, QTime(23, 59));

            //overdue
            NotificationManager::instance().schedule(
                Notification(newTask.id,
                             "Task Reminder",
                             "⚠️ Overdue: " + newTask.title,
                             dueAt.addSecs(60))
                );
        }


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
        NotificationManager::instance().removeByTaskId(id);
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
        qDebug() << "Tasks saved to:" << folder + "/tasks.json";
        QDir().mkpath(folder);
        return folder + "/tasks.json";
    }

    //function that contains the actual logic to save details to JSON
    bool save()
    {
        //get path and initialize root using the nextID in our json
        QString path = getSavePath();
        QJsonObject root;
        root["nextId"] = nextId;

        QJsonArray jsonArray;

        //iterate over the array of tasks
        for (int i = 0; i < (int)tasks.size(); i++)
        {
            //create pointer to our current index of tasks
            const Task& t = tasks[i];

            //create and initialize values of current JSON values with pointer
            QJsonObject obj;
            obj["id"] = t.id;
            obj["title"] = t.title;
            obj["description"] = t.description;

            //when initializing date make sure its valid before converting
            if (t.deadlineDate.isValid())
            {
                obj["deadlineDate"] = t.deadlineDate.toString(Qt::ISODate);
            }
            else
            {
                obj["deadlineDate"] = "";
            }

            if (t.taskDateOnCalendar.isValid())
            {
                obj["taskDateOnCalendar"] = t.taskDateOnCalendar.toString(Qt::ISODate);
            }
            else
            {
                obj["taskDateOnCalendar"] = "";
            }

            obj["status"] = (int)t.status;
            obj["priority"] = (int)t.priority;

            jsonArray.append(obj); //append our task to array of tasks
        }

        root["tasks"] = jsonArray; //new root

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
    bool load()
    {   //get path to load from
        QString path = getSavePath();
        QFile file(path);

        //if file DNE then first time running app we can just return
        if (file.exists()==false)
        {
            return true;
        }

        //if we dont have permissions to open file return false for error
        if (!file.open(QIODevice::ReadOnly))
        {
            return false;
        }

        //initialize data through reading the file then close
        QByteArray data = file.readAll();
        file.close();

        //convert the data to json format and if file is not JSON form return
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject() == false)
        {
            return false;
        }

        //get the main JsonObject to access data
        QJsonObject root = doc.object();

        //make sure we start at the corect ID so we do not override any old tasks
        int loadedNextId = root.value("nextId").toInt(1);
        //prepare arrayTasks as the JSON array of tasks and loaded tasks to hold loaded tasks
        std::vector<Task> loadedTasks;
        QJsonArray arrayTasks = root.value("tasks").toArray();

        int maxIdSeen = 0; //intitialzie to prevent collision errors while loopng

        //iterate over tasks and load data
        for (int i = 0; i < arrayTasks.size(); i++)
        {
            //if invalid task skip to prevent crash
            if (arrayTasks[i].isObject()==false)
            {
                continue;
            }

            //access the jsons data
            QJsonObject jsonData = arrayTasks[i].toObject();

            //initialize Task struct t with our current task's JSON
            Task t;
            t.id = jsonData.value("id").toInt();
            t.title = jsonData.value("title").toString();
            t.description = jsonData.value("description").toString();

            //ensure date is valid before parse
            QString deadlineStr = jsonData.value("deadlineDate").toString();
            if (deadlineStr.isEmpty())
                t.deadlineDate = QDate();
            else
                t.deadlineDate = QDate::fromString(deadlineStr, Qt::ISODate);

            QString calStr = jsonData.value("taskDateOnCalendar").toString();
            if (calStr.isEmpty())
                t.taskDateOnCalendar = QDate();
            else
                t.taskDateOnCalendar = QDate::fromString(calStr, Qt::ISODate);

            t.status = (Status)jsonData.value("status").toInt((int)Status::CreationHold);
            t.priority = (Prio)jsonData.value("priority").toInt((int)Prio::CreationHold);

            //add task to the temp list and update max ID for collisions
            loadedTasks.push_back(t);
            if (t.id > maxIdSeen)
            {
            maxIdSeen = t.id;
            }
        }

        tasks = loadedTasks;//overwrite current tasks with temp array we created when loading

        //update nextID to be correct no matter what
        nextId = loadedNextId;
        if (nextId <= maxIdSeen)
            nextId = maxIdSeen + 1;

        //iterate over tasks and schedule noti for loaded tasks
        for (const Task& t : tasks)
        {
            if (!t.deadlineDate.isValid())
                continue;

            QDateTime dueAt(t.deadlineDate, QTime(23, 59));

            NotificationManager::instance().schedule(
                Notification(t.id,
                             "Task Reminder",
                             "⚠️ Overdue: " + t.title,
                             dueAt.addSecs(60))
                );
        }


        //refresh ui and return
        notifyObservers();
        return true;
    }

private:
    std::vector<Task> tasks;
    int nextId;
};

#endif // TASKMANAGER_H
