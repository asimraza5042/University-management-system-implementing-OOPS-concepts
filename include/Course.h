#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include <iostream>
using namespace std;

// ============================================================
// CLASS: Course
// OOP Concepts: Encapsulation, Constructors, Destructor,
//               Operator Overloading, Const functions,
//               Static Members, Function Overloading
// ============================================================
class Course {
private:
    string courseCode;
    string courseName;
    string instructor;
    int    creditHours;
    int    maxCapacity;
    int    currentEnrollment;
    string schedule;           // e.g. "Mon/Wed 10:00-11:30"
    string room;

    static int totalCourses;

public:
    // Default Constructor
    Course();

    // Parameterized Constructor
    Course(const string& code, const string& name,
           const string& instructor, int credits,
           int maxCapacity, const string& schedule,
           const string& room);

    // Copy Constructor
    Course(const Course& other);

    // Destructor
    ~Course();

    // Setters
    void setCourseCode  (const string& code);
    void setCourseName  (const string& name);
    void setInstructor  (const string& inst);
    void setCreditHours (int credits);
    void setMaxCapacity (int cap);
    void setSchedule    (const string& sched);
    void setRoom        (const string& room);

    // Getters (const)
    string getCourseCode()       const;
    string getCourseName()       const;
    string getInstructor()       const;
    int    getCreditHours()      const;
    int    getMaxCapacity()      const;
    int    getCurrentEnrollment()const;
    string getSchedule()         const;
    string getRoom()             const;
    bool   isFull()              const;
    int    getAvailableSeats()   const;

    // Enroll/drop
    bool enrollStudent();
    bool dropStudent();

    // Static
    static int getTotalCourses();

    // Display — overloaded
    void displayInfo()         const;
    void displayInfo(bool full)const;

    // Operator overloading
    bool     operator==(const Course& other) const;  // same course code?
    bool     operator< (const Course& other) const;  // by credit hours
    Course   operator+ (const Course& other) const;  // merge two (combined credits)

    friend ostream& operator<<(ostream& os, const Course& c);
};

#endif
