#ifndef EVENTMANAGER_H
#define EVENTMANAGER_H

#include <iostream>
#include <vector>
#include "Event.h"
using namespace std;

// ─────────────────────────────────────────────
//  EventManager class
// ─────────────────────────────────────────────
class EventManager
{
private:
    vector<Event*> events;

public:
    void addEvent(Event* e)
    {
        events.push_back(e);
    }

    int count() const
    {
        return (int)events.size();
    }

    void listEvents() const
    {
        if (events.empty()) { cout << "  No events added yet.\n"; return; }
        for (int i = 0; i < (int)events.size(); i++)
            cout << "  [" << i << "] " << events[i]->getName() << endl;
    }

    Event* getEvent(int i)
    {
        if (i >= 0 && i < (int)events.size()) return events[i];
        return nullptr;
    }

    void showAll() const
    {
        if (events.empty()) { cout << "  No events to display.\n"; return; }
        for (auto* e : events) e->display();
    }

    ~EventManager()
    {
        for (auto* e : events) delete e;
    }
};

#endif // EVENTMANAGER_H
