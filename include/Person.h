#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

// ============================================================
// CLASS: Person
// OOP Concepts: Encapsulation, Constructors, Destructor,
//               Static Members, Const functions, this pointer,
//               Inline functions
// ============================================================
class Person {
private:
    string name;
    int    age;
    string cnic;

protected:
    string email;
    string phone;

public:
    static int totalPersons;   // Static member variable

    // Default Constructor
    Person();

    // Parameterized Constructor
    Person(const string& name, int age, const string& cnic,
           const string& email, const string& phone);

    // Copy Constructor
    Person(const Person& other);

    // Destructor
    virtual ~Person();

    // ---- Setters ----
    void setName (const string& name);
    void setAge  (int age);
    void setCnic (const string& cnic);
    void setEmail(const string& email);
    void setPhone(const string& phone);

    // ---- Getters (const member functions) ----
    string getName () const;
    int    getAge  () const;
    string getCnic () const;
    string getEmail() const;
    string getPhone() const;

    // Inline function — returns a greeting using 'this' pointer
    inline string greet() const {
        return "Hello, my name is " + this->name + ".";
    }

    // Static member function — does not need an object
    static int getTotalPersons();

    // Virtual function for runtime polymorphism
    virtual void displayInfo() const;

    // Pure virtual function — makes Person an abstract-like base
    virtual string getRole() const = 0;

    // Operator overloading — compare two persons by name
    bool operator==(const Person& other) const;

    // Operator overloading — print person using <<
    friend ostream& operator<<(ostream& os, const Person& p);
};

#endif
