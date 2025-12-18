#ifndef ALLTASKSVIEW_H
#define ALLTASKSVIEW_H

#include <QWidget>
#include "observable.h"
#include "taskmanager.h"
#include <QListWidget>
#include <QLabel>
#include <QVBoxLayout>

class TaskManager;
class TaskView;
class taskViewFactory;

//this class handles the window responsible for showing all tasks when the user clicks all task view

class AllTasksView : public QWidget, public Observer
{
    Q_OBJECT
public:
    explicit AllTasksView(TaskManager* manager, QWidget *parent = nullptr);

    void update();

private:
    void showAllTasksWindow();

    TaskManager* manager;
    QListWidget* tasksList;
    QLabel* title;

signals:
};

#endif // ALLTASKSVIEW_H
