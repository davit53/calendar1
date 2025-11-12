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

class QListWidgetItem;

class CalendarView : public QWidget
{
    Q_OBJECT

public:
    explicit CalendarView(QWidget *parent = nullptr);

private slots:
    void handleAddTask();
    void handleDateChanged();
    void taskClicked(QListWidgetItem* item);

private:
    QCalendarWidget *calendar;
    QListWidget *taskList;
    QPushButton *addTaskButton;
    QLabel *dateLabel;

    void loadTasksForDate(const QDate &date);


};

#endif // CALENDARVIEW_H
