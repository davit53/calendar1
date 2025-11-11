#include "taskview.h"

#include <QLabel>
#include <QVBoxLayout>

TaskView::TaskView(const QString titleOfTask, QWidget *parent) : QWidget(parent),

    mTitleLabel(new QLabel(titleOfTask, this))
{



}
