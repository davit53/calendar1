#include "calendarview.h"
#include "taskview.h"
#include "taskviewfactory.h"
#include <QInputDialog>
#include <QListWidgetItem>

CalendarView::CalendarView(QWidget *parent)
    : QWidget(parent)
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

    // signals
    connect(calendar, &QCalendarWidget::selectionChanged, this, &CalendarView::handleDateChanged);
    connect(addTaskButton, &QPushButton::clicked, this, &CalendarView::handleAddTask);

    // signal for opening a task when clicked
    connect(taskList, &QListWidget::itemClicked, this, &CalendarView::taskClicked);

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
    QString task = QInputDialog::getText(this, "New Task", "Task name:", QLineEdit::Normal, "", &ok);

    if (ok && !task.isEmpty())
        taskList->addItem(task);
}

void CalendarView::loadTasksForDate(const QDate &date)
{
    taskList->clear();
    dateLabel->setText("Tasks for " + date.toString("ddd, MMM d yyyy"));
}

void CalendarView::taskClicked(QListWidgetItem* item)
{
    if (item == nullptr)
    {
        return;
    }

    //get the title of task and store it
    QString titleOfTask= item -> text();
    TaskView* myTask = new TaskView(titleOfTask, nullptr);
    TaskView* tv = myTask;

    //clean up
    tv->setAttribute(Qt::WA_DeleteOnClose);
    tv->show();
}
