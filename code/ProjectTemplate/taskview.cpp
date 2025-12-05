#include "taskview.h"

#include <QLabel>
#include <QVBoxLayout>
#include "taskmanager.h"
#include "QPushButton"

TaskView::TaskView(TaskManager* manager, int taskID,
                   const QString titleOfTask,
                   const QString description,
                   QWidget *parent)
    : QWidget(parent), manager(manager), taskId(taskID),

    //make the box for the task and the text variables
    mTitleLabel(new QLabel(titleOfTask, this)),
    mTaskDescriptionLabel(new QLabel(description, this)),
    mLayout(new QVBoxLayout(this))
{
    //make the title the name of the window
    setWindowTitle(titleOfTask);
    //set to decent size
    resize(270, 150);

    //make sure description wraps if it is longer than page width
    mTaskDescriptionLabel->setWordWrap(true);

    //create title and desc label to show which is which in task view
    QLabel* titleHeader = new QLabel("Task:", this);
    QLabel* descHeader = new QLabel("Description:", this);

    //make labels bold
    QFont boldFont;
    boldFont.setBold(true);
    titleHeader->setFont(boldFont);
    descHeader->setFont(boldFont);

    //add delete button
    mDeleteButton = new QPushButton("Delete Task", this);

    //adding all widgets
    mLayout->addWidget(titleHeader);
    mLayout->addWidget(mTitleLabel);
    mLayout->addWidget(descHeader);
    mLayout->addWidget(mTaskDescriptionLabel);
    setLayout(mLayout);

    //connect the button so it can send a signal
    connect(mDeleteButton, &QPushButton::clicked, this, &TaskView::handleDelete);

}

//methods for setting task and desc
void TaskView::setTaskTitle(const QString titleOfTask)
{
    mTitleLabel->setText(titleOfTask);
    setWindowTitle(titleOfTask);
}
void TaskView::setTaskDescription(const QString description)
{
    mTaskDescriptionLabel->setText(description);
}

void TaskView::handleDelete()
{
    manager->deleteTask(taskId);
    close();
}
