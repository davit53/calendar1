#ifndef CALENDARVIEW_H
#define CALENDARVIEW_H

#include <QWidget>
#include <QCalendarWidget>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDate>

#include "TaskManager.h"

class QListWidgetItem;

// Displays calendar UI and updates automatically through Observer pattern.
class CalendarView : public QWidget, public Observer
{
    Q_OBJECT

public:
    explicit CalendarView(TaskManager *manager, QWidget *parent = nullptr);

    // Observer update() — called when TaskManager changes
    void update() override;

private slots:
    void handleAddTask();
    void handleDateChanged();
    void taskClicked(QListWidgetItem* item);

private:
    TaskManager *manager;

    QCalendarWidget *calendar;
    QListWidget *taskList;
    QPushButton *addTaskButton;
    QLabel *dateLabel;

    void loadTasksForDate(const QDate &date);
};

#endif // CALENDARVIEW_H
