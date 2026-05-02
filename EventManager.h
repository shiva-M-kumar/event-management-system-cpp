#ifndef EVENTMANAGER_H
#define EVENTMANAGER_H

#include <iostream>
#include <vector>
#include "Event.h"

using namespace std;

class EventManager
{
private:
    vector<Event*> events;

public:
    void addEvent(Event* e)
    {
        events.push_back(e);
    }

    int count()
    {
        return events.size();
    }

    void listEvents()
    {
        if (events.size() == 0)
        {
            cout << "No events added yet.\n";
            return;
        }

        for (int i = 0; i < events.size(); i++)
        {
            cout << i << " : " << events[i]->getName() << endl;
        }
    }

    Event* getEvent(int i)
    {
        if (i >= 0 && i < events.size())
        {
            return events[i];
        }
        else
        {
            return NULL;
        }
    }

    void showAll()
    {
        if (events.size() == 0)
        {
            cout << "No events to display.\n";
            return;
        }

        for (int i = 0; i < events.size(); i++)
        {
            events[i]->display();
        }
    }

    ~EventManager()
    {
        for (int i = 0; i < events.size(); i++)
        {
            delete events[i];
        }
    }
};
#endif

#endif
