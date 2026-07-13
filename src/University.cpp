#include "../include/University.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
using namespace std;

int University::totalUniversities = 0;

// ---- Default Constructor ----
University::University()
    : uniName("Unknown University"), location("Unknown"), foundedYear(2000) {
    totalUniversities++;
}

// ---- Parameterized Constructor ----
University::University(const string& name, const string& location, int year)
    : uniName(name), location(location), foundedYear(year) {
    totalUniversities++;
}

// ---- Destructor — cleans up all heap-allocated persons ----
University::~University() {
    for (Student*           s  : students)          delete s;
    for (Faculty*           f  : faculty)           delete f;
    for (Staff*             st : staff)             delete st;
    for (GraduateStudent*   gs : gradStudents)      delete gs;
    for (TeachingAssistant* ta : teachingAssistants) delete ta;
    totalUniversities--;
}

// ---- Setters ----
void University::setName    (const string& n) { uniName   = n; }
void University::setLocation(const string& l) { location  = l; }

// ---- Getters ----
string University::getName()        const { return uniName;     }
string University::getLocation()    const { return location;    }
int    University::getFoundedYear() const { return foundedYear; }

// ---- Student Management ----
void University::addStudent(Student* s) {
    students.push_back(s);
    cout << "[University] Student " << s->getName() << " added.\n";
}

void University::addGradStudent(GraduateStudent* gs) {
    gradStudents.push_back(gs);
    cout << "[University] Graduate student " << gs->getName() << " added.\n";
}

void University::addTeachingAssistant(TeachingAssistant* ta) {
    teachingAssistants.push_back(ta);
    cout << "[University] TA " << ta->getName() << " added.\n";
}

void University::removeStudent(const string& id) {
    auto it = find_if(students.begin(), students.end(),
                      [&](Student* s){ return s->getStudentID() == id; });
    if (it != students.end()) {
        cout << "[University] Student " << (*it)->getName() << " removed.\n";
        delete *it;
        students.erase(it);
    } else {
        cout << "[University] Student ID " << id << " not found.\n";
    }
}

void University::displayAllStudents() const {
    cout << "\n======== ALL STUDENTS (" << students.size()
         << " undergrad, " << gradStudents.size()
         << " grad, " << teachingAssistants.size() << " TAs) ========\n";

    cout << "\n-- Undergraduate Students --\n";
    for (Student* s : students)          s->displayInfo();

    cout << "\n-- Graduate Students --\n";
    for (GraduateStudent* gs : gradStudents) gs->displayInfo();

    cout << "\n-- Teaching Assistants --\n";
    for (TeachingAssistant* ta : teachingAssistants) ta->displayInfo();

    cout << "==============================================\n";
}

Student* University::findStudent(const string& id) const {
    for (Student* s : students)
        if (s->getStudentID() == id) return s;
    return nullptr;
}

// ---- Faculty Management ----
void University::addFaculty(Faculty* f) {
    faculty.push_back(f);
    cout << "[University] Faculty " << f->getName() << " added.\n";
}

void University::removeFaculty(const string& id) {
    auto it = find_if(faculty.begin(), faculty.end(),
                      [&](Faculty* f){ return f->getFacultyID() == id; });
    if (it != faculty.end()) {
        cout << "[University] Faculty " << (*it)->getName() << " removed.\n";
        delete *it;
        faculty.erase(it);
    }
}

void University::displayAllFaculty() const {
    cout << "\n======== ALL FACULTY (" << faculty.size() << ") ========\n";
    for (Faculty* f : faculty) f->displayInfo();
    cout << "======================================\n";
}

Faculty* University::findFaculty(const string& id) const {
    for (Faculty* f : faculty)
        if (f->getFacultyID() == id) return f;
    return nullptr;
}

// ---- Staff Management ----
void University::addStaff(Staff* s) {
    staff.push_back(s);
    cout << "[University] Staff " << s->getName() << " added.\n";
}

void University::displayAllStaff() const {
    cout << "\n======== ALL STAFF (" << staff.size() << ") ========\n";
    for (Staff* s : staff) s->displayInfo();
    cout << "===================================\n";
}

// ---- Department Management ----
void University::addDepartment(const Department& d) {
    departments.push_back(d);
    cout << "[University] Department " << d.getDeptName() << " added.\n";
}

void University::displayDepartments() const {
    cout << "\n======== DEPARTMENTS (" << departments.size() << ") ========\n";
    for (const Department& d : departments) d.display(true);
    cout << "=========================================\n";
}

// ---- Course Management ----
void University::addCourse(const Course& c) {
    courses.push_back(c);
    cout << "[University] Course " << c.getCourseCode() << " - " << c.getCourseName() << " added.\n";
}

void University::displayCourses() const {
    cout << "\n======== COURSES (" << courses.size() << ") ========\n";
    for (const Course& c : courses) c.displayInfo(true);
    cout << "===================================\n";
}

Course* University::findCourse(const string& code) {
    for (Course& c : courses)
        if (c.getCourseCode() == code) return &c;
    return nullptr;
}

// ---- GPA Statistics using templates ----
void University::showGpaStatistics() const {
    vector<double> gpas;
    for (Student* s : students)   gpas.push_back(s->getGpa());
    for (GraduateStudent* gs : gradStudents) gpas.push_back(gs->getGpa());

    if (gpas.empty()) {
        cout << "[Stats] No students to compute GPA stats.\n";
        return;
    }

    DataStore<double> gpaStore("GPA Stats", (int)gpas.size() + 10);
    for (double g : gpas) gpaStore.add(g);

    cout << "\n";
    gpaStore.displayStats();

    // Function templates
    cout << "  Highest GPA : " << findMax(gpas)     << "\n";
    cout << "  Lowest GPA  : " << findMin(gpas)     << "\n";
    cout << "  Average GPA : " << computeAverage(gpas) << "\n";
}

// ---- Salary Statistics ----
void University::showSalaryStats() const {
    vector<double> salaries;
    for (Faculty* f : faculty) salaries.push_back(f->getSalary());
    for (Staff*   s : staff)   salaries.push_back(s->getSalary());

    if (salaries.empty()) {
        cout << "[Stats] No salary data.\n";
        return;
    }

    DataStore<double> salStore("Salary Stats", (int)salaries.size() + 10);
    for (double s : salaries) salStore.add(s);
    salStore.displayStats();

    cout << "  Max Salary : PKR " << findMax(salaries) << "\n";
    cout << "  Min Salary : PKR " << findMin(salaries) << "\n";
}

// ---- displaySummary() — overloaded version 1 ----
void University::displaySummary() const {
    cout << "\n============================================\n";
    cout << "  University  : " << uniName     << "\n"
         << "  Location    : " << location    << "\n"
         << "  Founded     : " << foundedYear << "\n"
         << "  Students    : " << students.size() + gradStudents.size() + teachingAssistants.size() << "\n"
         << "  Faculty     : " << faculty.size()     << "\n"
         << "  Staff       : " << staff.size()       << "\n"
         << "  Departments : " << departments.size() << "\n"
         << "  Courses     : " << courses.size()     << "\n";
    cout << "============================================\n";
}

// ---- displaySummary(detailed) — overloaded version 2 ----
void University::displaySummary(bool detailed) const {
    displaySummary();
    if (detailed) {
        displayAllStudents();
        displayAllFaculty();
        displayAllStaff();
        displayDepartments();
        displayCourses();
    }
}

// ---- Static ----
int University::getTotalUniversities() { return totalUniversities; }

// ---- Operator+= (add department) ----
University& University::operator+=(const Department& dept) {
    departments.push_back(dept);
    cout << "[University] Department " << dept.getDeptName()
         << " added via operator+=.\n";
    return *this;
}

// Helper function to split a string by delimiter
static vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// Clear all data
void University::clearData() {
    for (Student* s : students) delete s;
    students.clear();
    for (Faculty* f : faculty) delete f;
    faculty.clear();
    for (Staff* st : staff) delete st;
    staff.clear();
    for (GraduateStudent* gs : gradStudents) delete gs;
    gradStudents.clear();
    for (TeachingAssistant* ta : teachingAssistants) delete ta;
    teachingAssistants.clear();
    departments.clear();
    courses.clear();
}

// Save data to file
bool University::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) return false;

    // 1. University details
    out << "[University]\n";
    out << uniName << "|" << location << "|" << foundedYear << "\n";

    // 2. Departments
    out << "[Departments]\n";
    for (const Department& d : departments) {
        out << d.getDeptName() << "|" << d.getDeptCode() << "|" << d.getHodName() << "|" << d.getEstablished() << "|";
        const auto& fids = d.getFacultyIDs();
        for (size_t i = 0; i < fids.size(); ++i) {
            out << fids[i] << (i + 1 < fids.size() ? "," : "");
        }
        out << "|";
        const auto& coff = d.getCourseOffered();
        for (size_t i = 0; i < coff.size(); ++i) {
            out << coff[i] << (i + 1 < coff.size() ? "," : "");
        }
        out << "\n";
    }

    // 3. Courses
    out << "[Courses]\n";
    for (const Course& c : courses) {
        out << c.getCourseCode() << "|" << c.getCourseName() << "|" << c.getInstructor() << "|"
            << c.getCreditHours() << "|" << c.getMaxCapacity() << "|" << c.getSchedule() << "|" << c.getRoom() << "\n";
    }

    // 4. Students (undergrad)
    out << "[Students]\n";
    for (Student* s : students) {
        out << s->getName() << "|" << s->getAge() << "|" << s->getCnic() << "|"
            << s->getEmail() << "|" << s->getPhone() << "|" << s->getStudentID() << "|"
            << s->getProgram() << "|" << s->getSemester() << "|" << s->getGpa() << "|";
        const auto& ec = s->getEnrolledCourses();
        for (size_t i = 0; i < ec.size(); ++i) {
            out << ec[i] << (i + 1 < ec.size() ? "," : "");
        }
        out << "\n";
    }

    // 5. Graduate Students
    out << "[GraduateStudents]\n";
    for (GraduateStudent* gs : gradStudents) {
        out << gs->getName() << "|" << gs->getAge() << "|" << gs->getCnic() << "|"
            << gs->getEmail() << "|" << gs->getPhone() << "|" << gs->getStudentID() << "|"
            << gs->getProgram() << "|" << gs->getSemester() << "|" << gs->getGpa() << "|"
            << gs->getThesisTitle() << "|" << gs->getSupervisorName() << "|" << gs->getResearchArea() << "|"
            << (gs->getIsFunded() ? "1" : "0") << "|" << gs->getStipend() << "|";
        const auto& ec = gs->getEnrolledCourses();
        for (size_t i = 0; i < ec.size(); ++i) {
            out << ec[i] << (i + 1 < ec.size() ? "," : "");
        }
        out << "\n";
    }

    // 6. Teaching Assistants
    out << "[TeachingAssistants]\n";
    for (TeachingAssistant* ta : teachingAssistants) {
        out << ta->getName() << "|" << ta->getAge() << "|" << ta->getCnic() << "|"
            << ta->getEmail() << "|" << ta->getPhone() << "|" << ta->getStudentID() << "|"
            << ta->getProgram() << "|" << ta->getSemester() << "|" << ta->getGpa() << "|"
            << ta->getTaID() << "|" << ta->getAssignedCourse() << "|" << ta->getSupervisingProf() << "|"
            << ta->getHourlyRate() << "|" << ta->getHoursPerWeek() << "|";
        const auto& ec = ta->getEnrolledCourses();
        for (size_t i = 0; i < ec.size(); ++i) {
            out << ec[i] << (i + 1 < ec.size() ? "," : "");
        }
        out << "\n";
    }

    // 7. Faculty
    out << "[Faculty]\n";
    for (Faculty* f : faculty) {
        out << f->getName() << "|" << f->getAge() << "|" << f->getCnic() << "|"
            << f->getEmail() << "|" << f->getPhone() << "|" << f->getFacultyID() << "|"
            << f->getDepartment() << "|" << f->getDesignation() << "|" << f->getSalary() << "|";
        const auto& tc = f->getTeachingCourses();
        for (size_t i = 0; i < tc.size(); ++i) {
            out << tc[i] << (i + 1 < tc.size() ? "," : "");
        }
        out << "\n";
    }

    // 8. Staff
    out << "[Staff]\n";
    for (Staff* st : staff) {
        out << st->getName() << "|" << st->getAge() << "|" << st->getCnic() << "|"
            << st->getEmail() << "|" << st->getPhone() << "|" << st->getStaffID() << "|"
            << st->getJobTitle() << "|" << st->getDepartment() << "|" << st->getSalary() << "|"
            << (st->isFullTimeStaff() ? "1" : "0") << "\n";
    }

    return true;
}

// Load data from file
bool University::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) return false;

    clearData();

    string line;
    string section = "";

    while (getline(in, line)) {
        if (line.empty()) continue;
        if (line[0] == '[' && line[line.size() - 1] == ']') {
            section = line;
            continue;
        }

        vector<string> parts = split(line, '|');

        if (section == "[University]") {
            if (parts.size() >= 3) {
                uniName = parts[0];
                location = parts[1];
                foundedYear = stoi(parts[2]);
            }
        } 
        else if (section == "[Departments]") {
            if (parts.size() >= 4) {
                Department d(parts[0], parts[1], parts[2], stoi(parts[3]));
                if (parts.size() >= 5 && !parts[4].empty()) {
                    vector<string> fids = split(parts[4], ',');
                    for (const string& fid : fids) d.addFaculty(fid);
                }
                if (parts.size() >= 6 && !parts[5].empty()) {
                    vector<string> coff = split(parts[5], ',');
                    for (const string& cname : coff) d.addCourse(cname);
                }
                departments.push_back(d);
            }
        } 
        else if (section == "[Courses]") {
            if (parts.size() >= 7) {
                Course c(parts[0], parts[1], parts[2], stoi(parts[3]), stoi(parts[4]), parts[5], parts[6]);
                courses.push_back(c);
            }
        } 
        else if (section == "[Students]") {
            if (parts.size() >= 9) {
                Student* s = new Student(parts[0], stoi(parts[1]), parts[2], parts[3], parts[4],
                                         parts[5], parts[6], stoi(parts[7]), stod(parts[8]));
                if (parts.size() >= 10 && !parts[9].empty()) {
                    vector<string> ec = split(parts[9], ',');
                    for (const string& c : ec) s->enrollCourse(c);
                }
                students.push_back(s);
            }
        } 
        else if (section == "[GraduateStudents]") {
            if (parts.size() >= 14) {
                GraduateStudent* gs = new GraduateStudent(
                    parts[0], stoi(parts[1]), parts[2], parts[3], parts[4],
                    parts[5], parts[6], stoi(parts[7]), stod(parts[8]),
                    parts[9], parts[10], parts[11], parts[12] == "1", stod(parts[13])
                );
                if (parts.size() >= 15 && !parts[14].empty()) {
                    vector<string> ec = split(parts[14], ',');
                    for (const string& c : ec) gs->enrollCourse(c);
                }
                gradStudents.push_back(gs);
            }
        } 
        else if (section == "[TeachingAssistants]") {
            if (parts.size() >= 14) {
                TeachingAssistant* ta = new TeachingAssistant(
                    parts[0], stoi(parts[1]), parts[2], parts[3], parts[4],
                    parts[5], parts[6], stoi(parts[7]), stod(parts[8]),
                    parts[9], parts[10], parts[11], stod(parts[12]), stoi(parts[13])
                );
                if (parts.size() >= 15 && !parts[14].empty()) {
                    vector<string> ec = split(parts[14], ',');
                    for (const string& c : ec) ta->enrollCourse(c);
                }
                teachingAssistants.push_back(ta);
            }
        } 
        else if (section == "[Faculty]") {
            if (parts.size() >= 9) {
                Faculty* f = new Faculty(parts[0], stoi(parts[1]), parts[2], parts[3], parts[4],
                                         parts[5], parts[6], parts[7], stod(parts[8]));
                if (parts.size() >= 10 && !parts[9].empty()) {
                    vector<string> tc = split(parts[9], ',');
                    for (const string& c : tc) f->assignCourse(c);
                }
                faculty.push_back(f);
            }
        } 
        else if (section == "[Staff]") {
            if (parts.size() >= 10) {
                Staff* st = new Staff(parts[0], stoi(parts[1]), parts[2], parts[3], parts[4],
                                      parts[5], parts[6], parts[7], stod(parts[8]), parts[9] == "1");
                staff.push_back(st);
            }
        }
    }

    return true;
}
