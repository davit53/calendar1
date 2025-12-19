#ifndef AUTOSAVER_H
#define AUTOSAVER_H

#include "observer.h"
#include "taskmanager.h"

class AutoSaver : public Observer
{
public:
    //constructor for this object as an observer
    AutoSaver(TaskManager* m)
    {
        manager = m;
        manager->addObserver(this);
    }

    //automatically call whenever task manager changes using observer and save to disk
    void update() override
    {
        manager->save();
    }

private:
    TaskManager* manager;
};

#endif
