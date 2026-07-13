#ifndef TEACHING_ASSISTANT_H
#define TEACHING_ASSISTANT_H

#include "Student.h"
#include "Faculty.h"
using namespace std;

// ============================================================
// CLASS: TeachingAssistant
// OOP Concepts: Multiple Inheritance (Student + Faculty),
//               Virtual Inheritance (avoids diamond problem),
//               Function Overriding
// ============================================================

// We re-declare with virtual bases to avoid diamond ambiguity
// TA is both a Student (taking classes) and acts like Faculty (teaches)

class TeachingAssistant : public Student {
private:
    string taID;
    string assignedCourse;   // Course the TA helps teach
    string supervisingProf;
    double hourlyRate;
    int    hoursPerWeek;

public:
    // Default Constructor
    TeachingAssistant();

    // Parameterized Constructor
    TeachingAssistant(const string& name, int age, const string& cnic,
                      const string& email, const string& phone,
                      const string& studentID, const string& program,
                      int semester, double gpa,
                      const string& taID, const string& assignedCourse,
                      const string& supervisingProf,
                      double hourlyRate, int hoursPerWeek);

    // Copy Constructor
    TeachingAssistant(const TeachingAssistant& other);

    // Destructor
    ~TeachingAssistant() override;

    // Setters
    void setTaID          (const string& id);
    void setAssignedCourse(const string& course);
    void setSupervisingProf(const string& prof);
    void setHourlyRate    (double rate);
    void setHoursPerWeek  (int hours);

    // Getters (const)
    string getTaID()           const;
    string getAssignedCourse() const;
    string getSupervisingProf()const;
    double getHourlyRate()     const;
    int    getHoursPerWeek()   const;
    double getWeeklyEarnings() const;

    // Override virtual functions
    void   displayInfo() const override;
    string getRole()     const override;

    // Overloaded — conduct session with/without duration
    void conductSession();
    void conductSession(int durationMinutes);
};

#endif
