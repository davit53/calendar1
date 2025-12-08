#include "calendarview.h"
#include "taskview.h"
#include "taskviewfactory.h"
#include <QInputDialog>
#include <QListWidgetItem>
#include <QLineEdit>

CalendarView::CalendarView(TaskManager *manager, QWidget *parent)
    : QWidget(parent), manager(manager)
{
    calendar = new QCalendarWidget(this);
    taskList = new QListWidget(this);
    addTaskButton = new QPushButton("Add Task", this);
    dateLabel = new QLabel("Select a date to view tasks", this);

    // layout
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(calendar);
    layout->addWidget(dateLabel);
    layout->addWidget(taskList);
    layout->addWidget(addTaskButton);
    setLayout(layout);

    // Register as Observer
    manager->addObserver(this);

    // signals
    connect(calendar, &QCalendarWidget::selectionChanged,
            this, &CalendarView::handleDateChanged);

    //connect the signal for clicking on a date (double click needed therefore ::activated instead of ::clicked)
    connect(calendar, &QCalendarWidget::activated, this, &CalendarView::handleDateClicked);

    connect(addTaskButton, &QPushButton::clicked,
            this, &CalendarView::handleAddTask);

    connect(taskList, &QListWidget::itemClicked,
            this, &CalendarView::taskClicked);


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
    QString title = QInputDialog::getText(
        this, "New Task", "Task name:", QLineEdit::Normal, "", &ok);

    QString description = QInputDialog::getText(this, "Task Description", "Description", QLineEdit::Normal, "", &ok);

    //priority of task
    QStringList prioOptionsForDropdown;
    prioOptionsForDropdown << "Low" << "Medium" << "High";

    //select from dropdown
    QString choosePrio = QInputDialog::getItem(this, "Select Task Priority", "Select Priority: ", prioOptionsForDropdown, 1 , false, &ok);

    //assign priority based on what the user chose
    TaskManager::Prio prioValue = TaskManager::Prio::CreationHold;

    if(choosePrio == "Low")
    {
        prioValue = TaskManager::Prio::Low;
    }
    else if(choosePrio == "Medium")
    {
        prioValue = TaskManager::Prio::Medium;
    }
    else if(choosePrio == "High")
    {
        prioValue = TaskManager::Prio::High;
    }

    //status of task
    QStringList statusOptionsForDropdown;
    statusOptionsForDropdown << "Not Started" << "In Progress" << "Done";

    //select status from dropdown
    QString chooseStatus = QInputDialog::getItem(this, "Select Task Status", "Task Status: ", statusOptionsForDropdown, 0, false, &ok);


    //assign status based on what user chose
    TaskManager::Status statusValue = TaskManager::Status::CreationHold;

    if(chooseStatus == "Not Started")
    {
        statusValue = TaskManager::Status::Uninitiated;
    }
    else if(chooseStatus == "In Progress")
    {
        statusValue = TaskManager::Status::InProgress;
    }
    else if(chooseStatus == "Done")
    {
        statusValue = TaskManager::Status::Done;
    }

    //deadline of task

    QString deadlineUserInput = QInputDialog::getText(this, "Task Deadline", "Please Enter Deadline [YYYY-MM-DD]: ", QLineEdit::Normal, QDate::currentDate().toString("YYYY-MM-DD"), &ok);

    QDate deadlineDate = QDate::fromString(deadlineUserInput, "yyyy-MM-dd");

    if(deadlineDate.isValid() == false)
    {
        deadlineDate = QDate();
    }

    QDate taskDateOnCalendar = deadlineDate;

    // repleace default values with user added value
    if (ok && !title.isEmpty()) {
        manager -> addTask(title, description, deadlineDate, statusValue, prioValue, taskDateOnCalendar); //notify observers automatically
    }



}


/**
 * @brief CalendarView::loadTasksForDate
 * @param date
 * this function loops through all tasks and adds a QListWidgetItem for each task
 */
void CalendarView::loadTasksForDate(const QDate &date)
{
    taskList->clear();
    dateLabel->setText("Tasks for " + date.toString("ddd, MMM d yyyy"));

    //store list of tasks from task mamager
    const std::vector<TaskManager::Task> &tasks = manager -> getTasks();

    // show the title in the list
    for (const TaskManager::Task &t : tasks)
    {

        if(t.taskDateOnCalendar == date)
        {
            QListWidgetItem *item = new QListWidgetItem(t.title, taskList);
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

    QString title = QInputDialog::getText(this, "Create Task", "Title: ", QLineEdit::Normal, "", &ok);

    if(ok || title.isEmpty() == false)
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


    //priority of task
    QStringList prioOptionsForDropdown;
    prioOptionsForDropdown << "Low" << "Medium" << "High";

    //select from dropdown
    QString choosePrio = QInputDialog::getItem(this, "Select Task Priority", "Select Priority: ", prioOptionsForDropdown, 1 , false, &ok);

    //assign priority based on what the user chose
    TaskManager::Prio prioValue = TaskManager::Prio::CreationHold;

    if(choosePrio == "Low")
    {
        prioValue = TaskManager::Prio::Low;
    }
    else if(choosePrio == "Medium")
    {
        prioValue = TaskManager::Prio::Medium;
    }
    else if(choosePrio == "High")
    {
        prioValue = TaskManager::Prio::High;
    }

    //status of task
    QStringList statusOptionsForDropdown;
    statusOptionsForDropdown << "Not Started" << "In Progress" << "Done";

    //select status from dropdown
    QString chooseStatus = QInputDialog::getItem(this, "Select Task Status", "Task Status: ", statusOptionsForDropdown, 0, false, &ok);


    //assign status based on what user chose
    TaskManager::Status statusValue = TaskManager::Status::CreationHold;

    if(chooseStatus == "Not Started")
    {
        statusValue = TaskManager::Status::Uninitiated;
    }
    else if(chooseStatus == "In Progress")
    {
        statusValue = TaskManager::Status::InProgress;
    }
    else if(chooseStatus == "Done")
    {
        statusValue = TaskManager::Status::Done;
    }

    if (ok && title.isEmpty() == false)
    {
        manager -> addTask(title, description, userSelectedDate, statusValue, prioValue, userSelectedDate);
    }

    loadTasksForDate(userSelectedDate);
}
