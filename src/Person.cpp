#include "../include/Person.h"
#include <iostream>
using namespace std;

// Initialize static member
int Person::totalPersons = 0;

// ---- Default Constructor ----
Person::Person()
    : name("Unknown"), age(0), cnic("00000-0000000-0"),
      email("N/A"), phone("N/A") {
    totalPersons++;
    cout << "[Person] Default constructor called.\n";
}

// ---- Parameterized Constructor ----
Person::Person(const string& name, int age, const string& cnic,
               const string& email, const string& phone)
    : name(name), age(age), cnic(cnic), email(email), phone(phone) {
    totalPersons++;
}

// ---- Copy Constructor ----
Person::Person(const Person& other)
    : name(other.name), age(other.age), cnic(other.cnic),
      email(other.email), phone(other.phone) {
    totalPersons++;
    cout << "[Person] Copy constructor called for " << name << ".\n";
}

// ---- Destructor ----
Person::~Person() {
    totalPersons--;
}

// ---- Setters ----
void Person::setName (const string& n) { name  = n; }
void Person::setAge  (int a)           { age   = a; }
void Person::setCnic (const string& c) { cnic  = c; }
void Person::setEmail(const string& e) { email = e; }
void Person::setPhone(const string& p) { phone = p; }

// ---- Getters (const) ----
string Person::getName () const { return name;  }
int    Person::getAge  () const { return age;   }
string Person::getCnic () const { return cnic;  }
string Person::getEmail() const { return email; }
string Person::getPhone() const { return phone; }

// ---- Static function ----
int Person::getTotalPersons() { return totalPersons; }

// ---- Virtual displayInfo ----
void Person::displayInfo() const {
    cout << "  Name  : " << name  << "\n"
         << "  Age   : " << age   << "\n"
         << "  CNIC  : " << cnic  << "\n"
         << "  Email : " << email << "\n"
         << "  Phone : " << phone << "\n";
}

// ---- Operator== ----
bool Person::operator==(const Person& other) const {
    return (name == other.name && cnic == other.cnic);
}

// ---- operator<< (friend) ----
ostream& operator<<(ostream& os, const Person& p) {
    os << p.getRole() << " | " << p.name
       << " | Age: " << p.age
       << " | CNIC: " << p.cnic;
    return os;
}
