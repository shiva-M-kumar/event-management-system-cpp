#ifndef MENU_H
#define MENU_H

#include <iostream>
#include "EventManager.h"
#include "Utils.h"
using namespace std;


//  Create a new event (Concert or VirtualEvent)

void menuCreateEvent(EventManager& mgr)
{
    cout << "\n  Select Event Type:\n";
    cout << "  [1] Concert\n";
    cout << "  [2] Virtual Event\n";
    int choice = readInt("  Choice: ");

    string    eName = readString("\n  Event Name : ");
    int       cap   = readInt   ("  Capacity   : ");
    Artist    art   = inputArtist();
    Organizer org   = inputOrganizer();

    if (choice == 1)
    {
        string venue = readString("\n  Venue : ");
        string date  = readString("  Date  : ");
        mgr.addEvent(new Concert(eName, cap, art, org, venue, date));
        cout << "  Concert \"" << eName << "\" created!\n";
    }
    else if (choice == 2)
    {
        string platform = readString("\n  Platform    : ");
        string link     = readString("  Stream Link : ");
        int    mv       = readInt   ("  Max Viewers : ");
        mgr.addEvent(new VirtualEvent(eName, cap, art, org, platform, link, mv));
        cout << "  Virtual Event \"" << eName << "\" created!\n";
    }
    else
    {
        cout << "  Invalid choice. Returning to main menu.\n";
    }
}


//  Manage an existing event

void menuManageEvent(EventManager& mgr)
{
    if (mgr.count() == 0)
    {
        cout << "  No events yet. Please create one first.\n";
        return;
    }

    cout << "\n  Select Event:\n";
    mgr.listEvents();
    int idx = readInt("  Event index: ");

    Event* ev = mgr.getEvent(idx);
    if (!ev) { cout << "  Invalid index.\n"; return; }

    bool back = false;
    while (!back)
    {
        cout << "\n  ---- Manage: " << ev->getName() << " ----\n";
        cout << "  [1] View event details\n";
        cout << "  [2] Add attendee\n";
        cout << "  [3] View attendees\n";
        cout << "  [4] Create ticket\n";
        cout << "  [5] View tickets\n";
        cout << "  [6] Sell a ticket\n";
        cout << "  [0] Back to main menu\n";
        int ch = readInt("  Choice: ");

        switch (ch)
        {
            case 1:
                ev->display();
                break;

            case 2:
            {
                string n = readString("  Attendee Name : ");
                int    a = readInt   ("  Attendee Age  : ");
                ev->addAttendee(new Attendee(n, a));
                cout << "  Attendee added.\n";
                break;
            }

            case 3:
                ev->displayAttendees();
                break;

            case 4:
            {
                string type  = readString("  Ticket Type (e.g. VIP / Regular) : ");
                double price = readDouble("  Ticket Price : Rs.");
                ev->createTicket(type, price);
                break;
            }

            case 5:
                ev->displayTickets();
                break;

            case 6:
            {
                cout << "\n  Available tickets:\n";
                ev->displayTickets();
                int ti = readInt("  Ticket index to sell: ");
                ev->sellTicket(ti);
                break;
            }

            case 0:
                back = true;
                break;

            default:
                cout << "  Invalid choice. Try again.\n";
        }
    }
}


//  Main menu loop

void runMainMenu(EventManager& mgr)
{
    cout << "\n  ============================================\n";
    cout << "        EVENT MANAGEMENT SYSTEM              \n";
    cout << "  ============================================\n";

    bool running = true;
    while (running)
    {
        cout << "\n  ===== MAIN MENU =====\n";
        cout << "  [1] Create new event\n";
        cout << "  [2] Manage an event\n";
        cout << "  [3] Show all events\n";
        cout << "  [0] Exit\n";
        int choice = readInt("  Choice: ");

        switch (choice)
        {
            case 1: menuCreateEvent(mgr); 
            break;
            case 2: menuManageEvent(mgr); 
            break;
            case 3: mgr.showAll();        
            break;
            case 0: running = false; cout << "  Goodbye!\n"; 
            break;
            default: cout << "  Invalid choice. Try again.\n";
        }
    }
}

#endif // MENU_H
