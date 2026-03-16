#ifndef EVENT_H
#define EVENT_H

#include <iostream>
#include <vector>
#include <string>
#include "Person.h"
#include "Ticket.h"
using namespace std;

// ─────────────────────────────────────────────
//  Base class: Event
// ─────────────────────────────────────────────
class Event
{
protected:
    string name;
    int capacity;
    Artist artist;
    Organizer organizer;
    vector<Attendee*> attendees;
    vector<Ticket> tickets;

public:
    Event(string n, int c, Artist a, Organizer o)
        : name(n), capacity(c), artist(a), organizer(o) {}

    string getName() const 
{ 
    return name; 
}

    virtual void display() const
    {
        cout << "\n  Event Name : " << name    << endl;
        cout << "  Capacity   : " << capacity << endl;
        artist.display();
        organizer.display();
        cout << "\n  Attendees registered: " << attendees.size() << endl;
        for (size_t i = 0; i < tickets.size(); i++)
        {
            cout << "  [" << i << "] ";
            tickets[i].display();
        }
        cout << "  Revenue : Rs." << revenue() << endl;
    }

    void addAttendee(Attendee* a)
    {
        if ((int)attendees.size() < capacity)
            attendees.push_back(a);
        else
            cout << "  Event is full!\n";
    }

    void displayAttendees() const
    {
        cout << "\n  Attendees for \"" << name << "\":" << endl;
        if (attendees.empty()) 
        { 
            cout << "  (none yet)\n"; 
            return; 
        }
        for (auto* a : attendees) a->display();
    }

    void createTicket(string type, double price)
    {
        tickets.push_back(Ticket(type, price));
        cout << "  Ticket [" << type << "] created.\n";
    }

    void sellTicket(int index)
    {
        if (index >= 0 && index < (int)tickets.size())
            tickets[index].sell();
        else
            cout << "  Invalid ticket index!\n";
    }

    void displayTickets() const
    {
        if (tickets.empty()) 
        { 
            cout << "  No tickets created yet.\n"; 
            return; 
        }
        for (size_t i = 0; i < tickets.size(); i++)
        {
            cout << "  [" << i << "] ";
            tickets[i].display();
        }
    }

    double revenue() const
    {
        double total = 0;
        for (const auto& t : tickets)
            if (t.isSold()) total += t.getPrice();
        return total;
    }

    virtual ~Event()
    {
        for (auto* a : attendees) delete a;
    }
};

// ─────────────────────────────────────────────
//  Derived class: Concert
// ─────────────────────────────────────────────
class Concert : public Event
{
private:
    string venue;
    string date;

public:
    Concert(string n, int c, Artist a, Organizer o, string v, string d)
        : Event(n, c, a, o), venue(v), date(d) {}

    void display() const override
    {
        cout << "\n========================================" << endl;
        cout << "  CONCERT: " << name  << endl;
        cout << "  Venue  : " << venue << endl;
        cout << "  Date   : " << date  << endl;
        cout << "========================================" << endl;
        Event::display();
    }
};

// ─────────────────────────────────────────────
//  Derived class: VirtualEvent
// ─────────────────────────────────────────────
class VirtualEvent : public Event
{
private:
    string platform;
    string link;
    int maxViewers;

public:
    VirtualEvent(string n, int c, Artist a, Organizer o,
                 string p, string l, int mv)
        : Event(n, c, a, o), platform(p), link(l), maxViewers(mv) {}

    void display() const override
    {
        cout << "\n========================================" << endl;
        cout << "  VIRTUAL EVENT: " << name       << endl;
        cout << "  Platform     : " << platform   << endl;
        cout << "  Link         : " << link        << endl;
        cout << "  Max Viewers  : " << maxViewers  << endl;
        cout << "========================================" << endl;
        Event::display();
    }
};

#endif // EVENT_H
