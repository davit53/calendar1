#include "taskview.h"

#include <QLabel>
#include <QVBoxLayout>

TaskView::TaskView(const QString titleOfTask, const QString description, QWidget *parent) : QWidget(parent),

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

    //add the widgets to the layout
    mLayout->addWidget(mTitleLabel);
    mLayout->addWidget(mTaskDescriptionLabel);
    setLayout(mLayout);

}

void TaskView::setTaskTitle(const QString titleOfTask)
{
    mTitleLabel->setText(titleOfTask);
    setWindowTitle(titleOfTask);
}

void TaskView::setTaskDescription(const QString description)
{
    mTaskDescriptionLabel->setText(description);
}
