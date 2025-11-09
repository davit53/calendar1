#include "calendarview.h"
#include <QInputDialog>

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
    QString task = QInputDialog::getText(this, "New Task",
                                         "Task name:", QLineEdit::Normal, "", &ok);
    if (ok && !task.isEmpty())
        taskList->addItem(task);
}

void CalendarView::loadTasksForDate(const QDate &date)
{
    taskList->clear();
    dateLabel->setText("Tasks for " + date.toString("ddd, MMM d yyyy"));
}
