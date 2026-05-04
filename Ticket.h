#ifndef TICKET_H
#define TICKET_H

#include <iostream>
#include <string>
using namespace std;

class Ticket
{
private:
    int ticketID;
    string type;
    double price;
    string seatNumber;
    string bookingTime;
    bool sold;

public:
    Ticket(int id, string t, double p, string seat, string time)
    {
        ticketID = id;
        type = t;
        price = p;
        seatNumber = seat;
        bookingTime = time;
        sold = false;
    }

    void sell()
    {
        sold = true;
    }

    bool isSold() const
    {
        return sold;
    }

    double getPrice() const
    {
        return price;
    }

    void display() const
    {
        cout << "Ticket ID: " << ticketID
             << ", Type: " << type
             << ", Price: " << price
             << ", Seat: " << seatNumber
             << ", Time: " << bookingTime
             << ", Status: " << (sold ? "Sold" : "Available") << endl;
    }
};

#endif
