#include "calendarview.h"
#include "taskview.h"
#include "taskviewfactory.h"
#include <QInputDialog>
#include <QListWidgetItem>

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

    connect(addTaskButton, &QPushButton::clicked,
            this, &CalendarView::handleAddTask);

    connect(taskList, &QListWidget::itemClicked,
            this, &CalendarView::taskClicked);

    loadTasksForDate(calendar->selectedDate());
}

void CalendarView::update()
{
    // Called automatically when TaskManager notifies observers
    loadTasksForDate(calendar->selectedDate());
}

void CalendarView::handleDateChanged()
{
    QDate date = calendar->selectedDate();
    loadTasksForDate(date);
}

void CalendarView::handleAddTask()
{
    bool ok;
    QString task = QInputDialog::getText(
        this, "New Task", "Task name:", QLineEdit::Normal, "", &ok);

    if (ok && !task.isEmpty()) {
        manager->addTask(task);    //notify observers automatically
    }
}

void CalendarView::loadTasksForDate(const QDate &date)
{
    taskList->clear();
    dateLabel->setText("Tasks for " + date.toString("ddd, MMM d yyyy"));

    // List all tasks (simple version for now)
    for (const QString &t : manager->getTasks()) {
        taskList->addItem(t);
    }
}

void CalendarView::taskClicked(QListWidgetItem* item)
{
    if (!item)
    {
        return;
    }

    //get the title of task and store it
    QString titleOfTask= item -> text();
    TaskView* myTask = taskViewFactory::create(titleOfTask);

    //clean up
    myTask->setAttribute(Qt::WA_DeleteOnClose);
    myTask->show();
}
