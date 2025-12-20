#ifndef MOCKOBSERVER_H
#define MOCKOBSERVER_H
#include "observer.h"
#include <gmock/gmock.h>

class mockobserver : public Observer
{

//this class is for mocking our observer interface (we expect update() to be called)
public:
    MOCK_METHOD(void, update, (), (override));
};

#endif // MOCKOBSERVER_H
