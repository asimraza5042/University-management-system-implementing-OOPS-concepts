#ifndef STAFF_H
#define STAFF_H

#include "Person.h"
using namespace std;

// ============================================================
// CLASS: Staff
// OOP Concepts: Hierarchical Inheritance (Person -> Staff),
//               Encapsulation, Function Overriding
// ============================================================
class Staff : public Person {
private:
    string staffID;
    string jobTitle;     // e.g. Admin, Librarian, Security
    string department;
    double salary;
    bool   isFullTime;

    static int totalStaff;

public:
    // Default Constructor
    Staff();

    // Parameterized Constructor
    Staff(const string& name, int age, const string& cnic,
          const string& email, const string& phone,
          const string& staffID, const string& jobTitle,
          const string& department, double salary, bool isFullTime);

    // Copy Constructor
    Staff(const Staff& other);

    // Destructor
    ~Staff() override;

    // Setters
    void setStaffID   (const string& id);
    void setJobTitle  (const string& title);
    void setDepartment(const string& dept);
    void setSalary    (double sal);
    void setFullTime  (bool ft);

    // Getters (const)
    string getStaffID()    const;
    string getJobTitle()   const;
    string getDepartment() const;
    double getSalary()     const;
    bool   isFullTimeStaff() const;

    // Static
    static int getTotalStaff();

    // Override virtual functions
    void   displayInfo() const override;
    string getRole()     const override;

    // Function overloading — log attendance with/without notes
    void logAttendance();
    void logAttendance(const string& notes);
};

#endif
