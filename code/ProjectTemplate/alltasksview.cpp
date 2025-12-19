#include "alltasksview.h"
#include "taskviewfactory.h"
#include "taskview.h"
#include "taskmanager.h"

AllTasksView::AllTasksView(TaskManager* manager, QWidget *parent) : QWidget(parent), manager(manager)
{

    //set basic properties
    setWindowTitle("All Taks");
    resize(300, 400);

    //make a QV box layout which arranges widgets vertically
    //good to display all tasks one after another vertically
    QVBoxLayout* mLayout = new QVBoxLayout(this);

    title = new QLabel("All Tasks View", this);
    tasksList = new QListWidget(this);


    mLayout -> addWidget(title);
    mLayout -> addWidget(tasksList);

    setLayout(mLayout);


    //connect(tasksList, &QListWidget::itemClicked, this, &AllTasksView::taskClicked);

    manager -> addObserver(this);

    showAllTasksWindow();

}

/**
 * @brief AllTasksView::update
 */
void AllTasksView::update()
{
    showAllTasksWindow();
}

/**
 * @brief AllTasksView::showAllTasksWindow
 * this function is responsible for displaying all the tasks in the window
 */
void AllTasksView::showAllTasksWindow()
{

    //remove all tasks currently displayed
    tasksList -> clear();

    //get the list for all tasks
    const std::vector<TaskManager::Task>& allTasks = manager -> getTasks();

    for(const TaskManager::Task& tempTask : allTasks)
    {

        //variable that will hold all info about task
        QString displayText;

        //display priority next to task name
        QString textForPrioroty;
        if(tempTask.priority == TaskManager::Prio::Low)
        {
            textForPrioroty = "Low";
        }
        else if(tempTask.priority == TaskManager::Prio::Medium)
        {
            textForPrioroty = "Medium";
        }
        else if(tempTask.priority == TaskManager::Prio::High)
        {
            textForPrioroty = "High";
        }
        else
        {
            textForPrioroty = "";
        }

        //display priority next to task name
        QString textForStatus;
        if(tempTask.status == TaskManager::Status::Uninitiated)
        {
            textForStatus = "Not Started";
        }
        else if(tempTask.status == TaskManager::Status::InProgress)
        {
            textForStatus = "In Progress";
        }
        else if(tempTask.status == TaskManager::Status::Done)
        {
            textForStatus = "Done";
        }
        else
        {
            textForStatus = "";
        }

        //add padding
        displayText = tempTask.title + "   Priority: " + textForPrioroty + " | Status: " + textForStatus;

        new QListWidgetItem(displayText, tasksList);
    }

}
