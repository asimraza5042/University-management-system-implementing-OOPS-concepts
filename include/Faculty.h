#ifndef FACULTY_H
#define FACULTY_H

#include "Person.h"
#include <vector>
using namespace std;

// ============================================================
// CLASS: Faculty
// OOP Concepts: Single Inheritance (from Person),
//               Encapsulation, Function Overriding
// ============================================================
class Faculty : public Person {
private:
    string        facultyID;
    string        department;
    string        designation;    // e.g. Lecturer, Asst. Prof
    double        salary;
    vector<string> teachingCourses;

    static int totalFaculty;

public:
    // Default Constructor
    Faculty();

    // Parameterized Constructor
    Faculty(const string& name, int age, const string& cnic,
            const string& email, const string& phone,
            const string& facultyID, const string& department,
            const string& designation, double salary);

    // Copy Constructor
    Faculty(const Faculty& other);

    // Destructor
    ~Faculty() override;

    // Setters
    void setFacultyID   (const string& id);
    void setDepartment  (const string& dept);
    void setDesignation (const string& desig);
    void setSalary      (double sal);

    // Getters (const)
    string getFacultyID()    const;
    string getDepartment()   const;
    string getDesignation()  const;
    double getSalary()       const;
    const vector<string>& getTeachingCourses() const { return teachingCourses; }

    // Teaching course management
    void assignCourse (const string& course);
    void removeCourse (const string& course);
    void showCourses  () const;

    // Static
    static int getTotalFaculty();

    // Override virtual functions
    void   displayInfo() const override;
    string getRole()     const override;

    // Function overloading — give raise by amount or by percentage
    void giveRaise(double amount);
    void giveRaise(double percent, bool isPercentage);

    // Operator overloading — compare faculty by salary
    bool operator>(const Faculty& other) const;
};

#endif
