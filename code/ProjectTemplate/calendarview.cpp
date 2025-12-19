#include "calendarview.h"
#include "taskview.h"
#include "taskviewfactory.h"
#include <QInputDialog>
#include <QListWidgetItem>
#include <QLineEdit>
#include "alltasksview.h"
#include <QMessageBox>

CalendarView::CalendarView(TaskManager *manager, QWidget *parent)
    : QWidget(parent), manager(manager)
{
    calendar = new QCalendarWidget(this);
    taskList = new QListWidget(this);
    addTaskButton = new QPushButton("Add Task", this);
    dateLabel = new QLabel("Select a date to view tasks", this);

    //button for viewing all tasks
    buttonViewAllTasks = new QPushButton("Display All Tasks", this);

    //button to create noti window
    buttonViewNotifications = new QPushButton("Notifications", this);
    notificationWindow = new NotificationWindow(this);


    // layout
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout -> addWidget(calendar);
    layout -> addWidget(dateLabel);
    layout -> addWidget(taskList);
    layout -> addWidget(addTaskButton);
    layout -> addWidget(buttonViewAllTasks);
    layout -> addWidget(buttonViewNotifications);
    setLayout(layout);

    // Register as Observer
    manager->addObserver(this);

    // signals
    connect(calendar, &QCalendarWidget::selectionChanged, this, &CalendarView::handleDateChanged);

    //connect the signal for clicking on a date (double click needed therefore ::activated instead of ::clicked)
    connect(calendar, &QCalendarWidget::activated, this, &CalendarView::handleDateClicked);

    connect(addTaskButton, &QPushButton::clicked, this, &CalendarView::handleAddTask);

    connect(taskList, &QListWidget::itemClicked, this, &CalendarView::taskClicked);

    //connect the signal for when viewing all tasks button clicked
    connect(buttonViewAllTasks, &QPushButton::clicked, this, &CalendarView::handleOpenAllTasksView);

    //connect signal for when viewing notifications clicked
    connect(buttonViewNotifications, &QPushButton::clicked, this, &CalendarView::handleOpenNotifications);

    loadTasksForDate(calendar->selectedDate());
}

/**
 * @brief CalendarView::update
 */
void CalendarView::update()
{
    // Called automatically when TaskManager notifies observers
    loadTasksForDate(calendar->selectedDate());
}

/**
 * @brief CalendarView::handleDateChanged
 */
void CalendarView::handleDateChanged()
{
    QDate date = calendar->selectedDate();
    loadTasksForDate(date);
}

/**
 * @brief CalendarView::handleAddTask
 */
void CalendarView::handleAddTask()
{
    //title and description

    bool ok = false;
    QString title;

    //call the helper function for title prompt
    if(checkValidTitle(title) == false)
    {
        return;
    }

    QString description = QInputDialog::getText(this, "Task Description", "Description", QLineEdit::Normal, "", &ok);


    TaskManager::Prio prioValue;
    TaskManager::Status statusValue;
    choosePrioAndStatus(prioValue, statusValue);

    //deadline of task
    QDate userDeadlineDate;
    if(checkValidDate(userDeadlineDate) == false)
    {
        return;
    }

    QDate taskDateOnCalendar = userDeadlineDate;

    // repleace default values with user added value
    if (ok && !title.isEmpty())
    {
        manager -> addTask(title, description, userDeadlineDate, statusValue, prioValue, taskDateOnCalendar); //notify observers automatically
    }



}


/**
 * @brief CalendarView::loadTasksForDate
 * @param date
 * this function loops through all tasks and adds a QListWidgetItem for each task and displays the name of each task in a box in CalendarView
 */
void CalendarView::loadTasksForDate(const QDate &date)
{
    taskList->clear();
    dateLabel->setText("Tasks for " + date.toString("ddd, MMM d yyyy"));

    //store list of tasks from task mamager
    const std::vector<TaskManager::Task> &tasks = manager -> getTasks();
    //hi


    // show the title in the list
    for (const TaskManager::Task &t : tasks)
    {

        if(t.taskDateOnCalendar == date)
        {

            //variable that will hold all info about task
            QString displayText;

            //display priority next to task name
            QString textForPrioroty;
            if(t.priority == TaskManager::Prio::Low)
            {
                textForPrioroty = "Low";
            }
            else if(t.priority == TaskManager::Prio::Medium)
            {
                textForPrioroty = "Medium";
            }
            else if(t.priority == TaskManager::Prio::High)
            {
                textForPrioroty = "High";
            }
            else
            {
                textForPrioroty = "";
            }

            //display priority next to task name
            QString textForStatus;
            if(t.status == TaskManager::Status::Uninitiated)
            {
                textForStatus = "Not Started";
            }
            else if(t.status == TaskManager::Status::InProgress)
            {
                textForStatus = "In Progress";
            }
            else if(t.status == TaskManager::Status::Done)
            {
                textForStatus = "Done";
            }
            else
            {
                textForStatus = "";
            }

            //add padding
            displayText = t.title + "   Priority: " + textForPrioroty + " | Status: " + textForStatus;


            //add to QListWidgetItem
            QListWidgetItem *item = new QListWidgetItem(displayText, taskList);

            //prio colours
            if (t.priority == TaskManager::Prio::High)
            {
                item -> setForeground(QBrush(Qt::red));
            }
            else if (t.priority == TaskManager::Prio::Medium)
            {
                item -> setForeground(QBrush(Qt::yellow));
            }
            else if (t.priority == TaskManager::Prio::Low)
            {
                item -> setForeground(QBrush(Qt::green));
            }

            item -> setData(Qt::UserRole, t.description);

            item -> setData(Qt::UserRole + 1, t.getId());

            taskList -> addItem(item);
        }


    }
}

/**
 * @brief CalendarView::taskClicked
 * @param item
 */
void CalendarView::taskClicked(QListWidgetItem* item)
{
    if (!item)
    {
        return;
    }

    //get the title and description of task and store it
    QString titleOfTask = item -> text();
    QString descriptionOfTask = item -> data(Qt::UserRole).toString();

    int id = item -> data(Qt::UserRole + 1).toInt();

    TaskView* myTask = taskViewFactory::create(manager, id, titleOfTask, descriptionOfTask);

    //clean up
    myTask->setAttribute(Qt::WA_DeleteOnClose);
    myTask->show();
}


/**
 * @brief CalendarView::handleDateClicked
 * the purpose of this function is to open a taskview when the user clicks a date
 */
void CalendarView::handleDateClicked()
{


    //hold the date that the user clicked on in a variable
    QDate userSelectedDate = calendar -> selectedDate();


    bool ok;
    ok = false;
    QString description = "";

    QString title;

    //call the helper function for title prompt
    if(checkValidTitle(title) == false)
    {
        return;
    }

    if(ok && title.isEmpty() == false)
    {
        description = QInputDialog::getText(this, "Create Task", "Task description: ", QLineEdit::Normal, "", &ok);
    }
    //if the user entered empty title, return
    else
    {
        return;
    }

    if(ok == false)
    {
        return;
    }


    TaskManager::Prio prioValue;
    TaskManager::Status statusValue;
    choosePrioAndStatus(prioValue, statusValue);

    if (ok && title.isEmpty() == false)
    {
        manager -> addTask(title, description, userSelectedDate, statusValue, prioValue, userSelectedDate);
    }

    loadTasksForDate(userSelectedDate);
}

/**
 * @brief CalendarView::choosePrioAndStatus
 * @param prio
 * @param status
 * this is a helper method that handles the setting of priority and status for tasks
 */
void CalendarView::choosePrioAndStatus(TaskManager::Prio &prioVal, TaskManager::Status &statusVal)
{

    bool ok;
    ok = false;

    //priority of task
    QStringList prioOptionsForDropdown;
    prioOptionsForDropdown << "Low" << "Medium" << "High";

    //select from dropdown
    QString choosePrio = QInputDialog::getItem(this, "Select Task Priority", "Select Priority: ", prioOptionsForDropdown, 1 , false, &ok);

    //assign priority based on what the user chose
    prioVal = TaskManager::Prio::CreationHold;

    if(choosePrio == "Low")
    {
        prioVal = TaskManager::Prio::Low;
    }
    else if(choosePrio == "Medium")
    {
        prioVal = TaskManager::Prio::Medium;
    }
    else if(choosePrio == "High")
    {
        prioVal = TaskManager::Prio::High;
    }

    //status of task
    QStringList statusOptionsForDropdown;
    statusOptionsForDropdown << "Not Started" << "In Progress" << "Done";

    //select status from dropdown
    QString chooseStatus = QInputDialog::getItem(this, "Select Task Status", "Task Status: ", statusOptionsForDropdown, 0, false, &ok);


    //assign status based on what user chose
    statusVal = TaskManager::Status::CreationHold;

    if(chooseStatus == "Not Started")
    {
        statusVal = TaskManager::Status::Uninitiated;
    }
    else if(chooseStatus == "In Progress")
    {
        statusVal = TaskManager::Status::InProgress;
    }
    else if(chooseStatus == "Done")
    {
        statusVal = TaskManager::Status::Done;
    }

}

/**
 * @brief CalendarView::handleOpenAllTasksView
 * this function opens an independant window from calendarview
 */
void CalendarView::handleOpenAllTasksView()
{


    AllTasksView* myView = new AllTasksView(manager);

    //delete the window when its closed
    myView -> setAttribute(Qt::WA_DeleteOnClose);

    //show the window
    myView -> show();
}

/**
 * @brief checkValidTitle
 * @param titleOut
 * @return this is a helper method that returns true if a title is conisdered valid, false otherwise
 */
bool CalendarView::checkValidTitle(QString &myTitle)
{
    bool ok = false;

    QString title = QInputDialog::getText(this, "Create Task", "Title: ", QLineEdit::Normal, "", &ok);

    //check if user pressed cancel
    if(ok == false)
    {
        return ok;
    }

    //check if title empty show error message using Qt box
    if(title.isEmpty())
    {
        QMessageBox::warning(this, "Invalid Title", "Task title can't be empty!");
        return false;
    }

    myTitle = title;

    return ok;
}

/**
 * @brief CalendarView::checkValidDate
 * @param myDeadLineDate
 * @return this is a helper method that returns true of the deadline date entered by the user is considered valid, false otherwise
 */
bool CalendarView::checkValidDate(QDate &myDeadLineDate)
{

    bool ok = false;

    QString deadlineUserInput = QInputDialog::getText(this, "Task Deadline", "Please Enter Deadline [YYYY-MM-DD]: ", QLineEdit::Normal, QDate::currentDate().toString("yyyy-MM-dd"), &ok);

    //check if user pressed cancel
    if(ok == false)
    {
        return ok;
    }

    //convert the string into a QDate
    QDate deadLineDate = QDate::fromString(deadlineUserInput, "yyyy-MM-dd");

    //use .isValid method to check if the date is valid, if not show error using Qt box
    if(deadLineDate.isValid() == false)
    {
        QMessageBox::warning(this, "Invalid Deadline", "Please follow this format: YYYY-MM-DD");
        return false;
    }

    myDeadLineDate = deadLineDate;

    return ok;

}

/**
 * @brief CalendarView::handleOpenNotifications
 * this function opens an independant window from calendarview
 */
void CalendarView::handleOpenNotifications()
{
    //show noti
    notificationWindow->refresh();
    notificationWindow->show();
    notificationWindow->raise();
    notificationWindow->activateWindow();
}
