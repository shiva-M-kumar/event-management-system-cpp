#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <limits>
#include "Person.h"
using namespace std;

//  Input utility functions

void clearInput()
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');   // Ignore all remaining characters in the input buffer until newline
}

int readInt(const string& prompt)
{
    int val;
    while (true)
    {
        cout << prompt;
        if (cin >> val) { 
            clearInput();
             return val; 
            }
        cout << "  Invalid input. Please enter a whole number.\n";
        cin.clear();
        clearInput();
    }
}

double readDouble(const string& prompt)
{
    double val;
    while (true)
    {
        cout << prompt;
        if (cin >> val) {
             clearInput(); return val; 
            }
        cout << "  Invalid input. Please enter a number.\n";
        cin.clear();
        clearInput();
    }
}

string readString(const string& prompt)
{
    string val;
    cout << prompt;
    getline(cin, val);
    return val;
}

//  Domain object input helpers

Artist inputArtist()
{
    cout << "\n  -- Enter Artist Details --\n";
    string n = readString("  Name  : ");
    int    a = readInt   ("  Age   : ");
    string g = readString("  Genre : ");
    double f = readDouble("  Fee   : Rs.");
    return Artist(n, a, g, f);
}

Organizer inputOrganizer()
{
    cout << "\n  -- Enter Organizer Details --\n";
    string n = readString("  Name : ");
    int    a = readInt   ("  Age  : ");
    return Organizer(n, a);
}

#endif // UTILS_H
