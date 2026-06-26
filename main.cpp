#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <stdexcept>

using namespace std;

class User {

protected:
    string username;
    string password;

public:
    User(string uname, string pwd) : username(uname), password(pwd) {}

    virtual void displayMenu() = 0; 

    bool login(string uname, string pwd) {
        return (username == uname && password == pwd);
    }
};

class Course;
class Student;
class Faculty;

vector<Course> courseList;
vector<Student> studentList;
vector<Faculty> facultyList;

class Course {

private:
    string courseName;
    int courseID;
    int capacity;
    int enrolledStudents;

public:
    Course(string name, int id, int cap) : courseName(name), courseID(id), capacity(cap), enrolledStudents(0) {}

    void displayCourse() const {
        cout << left << setw(10) << courseID << setw(25) << courseName << setw(10) << capacity << setw(10) << enrolledStudents << endl;
    }

    int getCourseID() const {
        return courseID; 
    }
    string getCourseName() const { 
        return courseName; 
    }
    int getCapacity() const { 
        return capacity; 
    }
    int getEnrolled() const { 
        return enrolledStudents; 
    }

    bool enrollStudent() {
        if (enrolledStudents < capacity) {
            enrolledStudents++;
            return true;
        }
        return false;
    }
};

class Student : public User {

private:
    int studentID;
    vector<int> registeredCourses;

public:
    Student(string uname, string pwd, int id) : User(uname, pwd), studentID(id) {}

    int getStudentID() const { 
        return studentID; 
    }

    void displayMenu() override {
        int choice;
        do {
            cout << "\n--- Student Menu ---\n";
            cout << "1. View Available Courses\n";
            cout << "2. Register for a Course\n";
            cout << "3. View Registered Courses\n";
            cout << "4. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                viewCourses();
                break;
            case 2:
                registerCourse();
                break;
            case 3:
                viewRegisteredCourses();
                break;
            case 4:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
            }
        } 
        while (choice != 4);
    }

    void viewCourses() {
        cout << "\nAvailable Courses:\n";
        cout << left << setw(10) << "Course ID" << setw(25) << "Course Name" << setw(10) << "Capacity" << setw(10) << "Enrolled" << endl;
        for (const auto& c : courseList) {
            c.displayCourse();
        }
    }

    void registerCourse() {
        int cid;
        cout << "Enter Course ID to register: ";
        cin >> cid;
        bool found = false;
        for (auto& c : courseList) {
            if (c.getCourseID() == cid) {
                found = true;
                if (c.enrollStudent()) {
                    registeredCourses.push_back(cid);
                    cout << "Successfully registered for " << c.getCourseName() << "!\n";
                } else {
                    cout << "Course is full!\n";
                }
                break;
            }
        }
        if (!found) cout << "Course not found!\n";
    }

    void viewRegisteredCourses() {
        cout << "\nRegistered Courses:\n";
        for (int cid : registeredCourses) {
            for (const auto& c : courseList) {
                if (c.getCourseID() == cid) {
                    cout << c.getCourseName() << "\n";
                    break;
                }
            }
        }
        if (registeredCourses.empty()) {
            cout << "No courses registered yet.\n";
        }
    }
};

class Faculty : public User {
private:
    int facultyID;
    vector<int> assignedCourses;

public:
    Faculty(string uname, string pwd, int id) : User(uname, pwd), facultyID(id) {}

    int getFacultyID() const { return facultyID; }

    void displayMenu() override {
        int choice;
        do {
            cout << "\n--- Faculty Menu ---\n";
            cout << "1. View Assigned Courses\n";
            cout << "2. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                viewAssignedCourses();
                break;
            case 2:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
            }
        } 
        while (choice != 2);
    }

    void assignCourse(int cid) {
        assignedCourses.push_back(cid);
    }

    void viewAssignedCourses() {
        cout << "\nAssigned Courses:\n";
        for (int cid : assignedCourses) {
            for (const auto& c : courseList) {
                if (c.getCourseID() == cid) {
                    cout << c.getCourseName() << "\n";
                    break;
                }
            }
        }
        if (assignedCourses.empty()) {
            cout << "No courses assigned yet.\n";
        }
    }
};

class Admin : public User {
public:
    Admin(string uname, string pwd) : User(uname, pwd) {}

    void displayMenu() override {
        int choice;
        do {
            cout << "\n--- Admin Menu ---\n";
            cout << "1. Add Course\n";
            cout << "2. Add Student\n";
            cout << "3. Add Faculty\n";
            cout << "4. Assign Course to Faculty\n";
            cout << "5. View All Courses\n";
            cout << "6. Logout\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                addCourse();
                break;
            case 2:
                addStudent();
                break;
            case 3:
                addFaculty();
                break;
            case 4:
                assignCourseToFaculty();
                break;
            case 5:
                viewCourses();
                break;
            case 6:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
            }
        } 
        while (choice != 6);
    }

    void addCourse() {
        string name;
        int id, cap;
        cout << "Enter Course Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Course ID: ";
        cin >> id;
        cout << "Enter Capacity: ";
        cin >> cap;

        courseList.push_back(Course(name, id, cap));
        cout << "Course added successfully!\n";
    }

    void addStudent() {
        string uname, pwd;
        int id;
        cout << "Enter Student Username: ";
        cin >> uname;
        cout << "Enter Password: ";
        cin >> pwd;
        cout << "Enter Student ID: ";
        cin >> id;

        studentList.push_back(Student(uname, pwd, id));
        cout << "Student added successfully!\n";
    }

    void addFaculty() {
        string uname, pwd;
        int id;
        cout << "Enter Faculty Username: ";
        cin >> uname;
        cout << "Enter Password: ";
        cin >> pwd;
        cout << "Enter Faculty ID: ";
        cin >> id;

        facultyList.push_back(Faculty(uname, pwd, id));
        cout << "Faculty added successfully!\n";
    }

    void assignCourseToFaculty() {
        int fid, cid;
        cout << "Enter Faculty ID: ";
        cin >> fid;
        cout << "Enter Course ID to assign: ";
        cin >> cid;

        bool facultyFound = false, courseFound = false;
        for (auto& f : facultyList) {
            if (f.getFacultyID() == fid) {
                facultyFound = true;
                for (const auto& c : courseList) {
                    if (c.getCourseID() == cid) {
                        courseFound = true;
                        f.assignCourse(cid);
                        cout << "Course assigned successfully!\n";
                        break;
                    }
                }
                break;
            }
        }

        if (!facultyFound)
            cout << "Faculty not found!\n";
        if (!courseFound)
            cout << "Course not found!\n";
    }

    void viewCourses() {
        cout << "\nAll Courses:\n";
        for (const auto& c : courseList) {
            c.displayCourse();
        }
    }
};

User* authenticate(string uname, string pwd) {
    static Admin admin("admin", "admin123");

    if (admin.login(uname, pwd))
        return &admin;

    for (auto& s : studentList) {
        if (s.login(uname, pwd))
            return &s;
    }
    for (auto& f : facultyList) {
        if (f.login(uname, pwd))
            return &f;
    }

    return nullptr;
}

int main() {
    cout << "Welcome to the University Course Registration System!\n";
    int attempts = 0;

    while (true) {
        string uname, pwd;
        cout << "\nUsername: ";
        cin >> uname;
        cout << "Password: ";
        cin >> pwd;

        User* user = authenticate(uname, pwd);

        if (user) {
            cout << "Login Successful!\n";
            user->displayMenu();
        } else {
            cout << "Invalid credentials! Try again.\n";
            attempts++;
            if (attempts >= 3) {
                cout << "Too many failed attempts. Exiting...\n";
                break;
            }
        }
    }

    cout << "Thank you for using the system. Goodbye!\n";
    system("pause");
    return 0;
}