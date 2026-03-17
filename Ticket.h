#ifndef TICKET_H
#define TICKET_H

#include <iostream>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  Ticket class
// ─────────────────────────────────────────────
//Ticket class to manage ticket details and status
class Ticket
{
private:
    string type;
    double price;
    bool sold;  // sold status (true=sold , false = not sold)

public:
//constructor to intialize ticket details
    Ticket(string t, double p) : type(t), price(p), sold(false) {

    }

    bool isSold() const { return sold; }

    double getPrice() const { return price; }

    void sell()
    {
        if (!sold)
        {
            sold = true;
            cout << "  Ticket sold successfully!\n";
        }
        else
        {
            cout << "  Ticket already sold.\n";
        }
    }
   //Display ticket details
    void display() const
    {
        cout << "  Type: " << type
             << " | Price: Rs." << price
             << " | Sold: " << (sold ? "Yes" : "No") << endl;
    }
};

#endif // TICKET_H
