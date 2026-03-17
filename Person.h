#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  Base class: Person
// ─────────────────────────────────────────────
/*This class represent a general person
it contains basic details like:
- Name of the person
-Age of the person
*/
class Person
{
protected:
    string name;
    int age;

public:
//constructor
    Person(string n, int a) : name(n), age(a) {

    }
// display basic data

    virtual void display() const
    {
        cout << "  Name : " << name << endl;
        cout << "  Age  : " << age  << endl;
    }
// destructor
    virtual ~Person() {

    }
};

// ─────────────────────────────────────────────
//  Derived class: Artist
// ─────────────────────────────────────────────
class Artist : public Person
{
private:
    string genre;
    double fee;

public:
// constructor
    Artist(string n, int a, string g, double f)
        : Person(n, a), genre(g), fee(f) {

        }
// override display
    void display() const override
    {
        cout << "\n  --- Artist ---" << endl;
        Person::display();// base call
        cout << "  Genre: " << genre << endl;
        cout << "  Fee  : Rs." << fee << endl;
    }
};

// ─────────────────────────────────────────────
//  Derived class: Organizer
// ─────────────────────────────────────────────
class Organizer : public Person
{
public:
//costructor
    Organizer(string n, int a) : Person(n, a) {}
// override display
    void display() const override
    {
        cout << "\n  --- Organizer ---" << endl;
        Person::display();
    }
};

// ─────────────────────────────────────────────
//  Derived class: Attendee
// ─────────────────────────────────────────────
class Attendee : public Person
{
public:
//constructor
    Attendee(string n, int a) : Person(n, a) {
      
    }
//override dispaly
    void display() const override
    {
        cout << "  Attendee -> " << name << " (Age: " << age << ")" << endl;
    }
};

#endif // PERSON_H
