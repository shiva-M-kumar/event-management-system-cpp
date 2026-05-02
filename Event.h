#ifndef EVENT_H
#define EVENT_H

#include <iostream>
#include <vector>
#include <string>
#include "Person.h"
#include "Ticket.h"

using namespace std;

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
    {
        name = n;
        capacity = c;
        artist = a;
        organizer = o;
    }

    string getName()
    {
        return name;
    }

    virtual void display()
    {
        cout << "\nEvent Name: " << name << endl;
        cout << "Capacity: " << capacity << endl;

        artist.display();
        organizer.display();

        cout << "\nTotal Attendees: " << attendees.size() << endl;

        for (int i = 0; i < tickets.size(); i++)
        {
            cout << "Ticket " << i << ": ";
            tickets[i].display();
        }

        cout << "Revenue: " << revenue() << endl;
    }

    void addAttendee(Attendee* a)
    {
        if (attendees.size() < capacity)
        {
            attendees.push_back(a);
        }
        else
        {
            cout << "Event Full!" << endl;
        }
    }

    void displayAttendees()
    {
        cout << "\nAttendees List:\n";

        if (attendees.size() == 0)
        {
            cout << "No attendees\n";
            return;
        }

        for (int i = 0; i < attendees.size(); i++)
        {
            attendees[i]->display();
        }
    }

    void createTicket(string type, double price)
    {
        Ticket t(type, price);
        tickets.push_back(t);
        cout << "Ticket Created\n";
    }

    void sellTicket(int index)
    {
        if (index >= 0 && index < tickets.size())
        {
            tickets[index].sell();
        }
        else
        {
            cout << "Invalid Ticket\n";
        }
    }

    void displayTickets()
    {
        if (tickets.size() == 0)
        {
            cout << "No Tickets\n";
            return;
        }

        for (int i = 0; i < tickets.size(); i++)
        {
            tickets[i].display();
        }
    }

    double revenue()
    {
        double total = 0;

        for (int i = 0; i < tickets.size(); i++)
        {
            if (tickets[i].isSold())
            {
                total = total + tickets[i].getPrice();
            }
        }

        return total;
    }

    ~Event()
    {
        for (int i = 0; i < attendees.size(); i++)
        {
            delete attendees[i];
        }
    }
};

// -------- Derived Class: Concert --------
class Concert : public Event
{
private:
    string venue;
    string date;

public:
    Concert(string n, int c, Artist a, Organizer o, string v, string d)
        : Event(n, c, a, o)
    {
        venue = v;
        date = d;
    }

    void display()
    {
        cout << "\n--- Concert ---\n";
        cout << "Venue: " << venue << endl;
        cout << "Date: " << date << endl;

        Event::display();
    }
};

// -------- Derived Class: VirtualEvent --------
class VirtualEvent : public Event
{
private:
    string platform;
    string link;
    int maxViewers;

public:
    VirtualEvent(string n, int c, Artist a, Organizer o,
                 string p, string l, int mv)
        : Event(n, c, a, o)
    {
        platform = p;
        link = l;
        maxViewers = mv;
    }

    void display()
    {
        cout << "\n--- Virtual Event ---\n";
        cout << "Platform: " << platform << endl;
        cout << "Link: " << link << endl;
        cout << "Max Viewers: " << maxViewers << endl;

        Event::display();
    }
};

#endif
