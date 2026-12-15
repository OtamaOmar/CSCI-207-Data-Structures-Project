#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>
using namespace std;

class Student {
protected:
    int id;
    string name, email, phone, address, password;
    Student* next;

public:
    Student(int id, string name, string email, string phone, string address, string password)
        : id(id), name(name), email(email), phone(phone), address(address), password(password), next(nullptr) {
    }

    int getId() const { return id; }
    string getName() const { return name; }
    void setNext(Student* nextStudent) { next = nextStudent; }
    Student* getNext() const { return next; }

    void display() const {
        cout << "ID: " << id << ", Name: " << name << ", Email: " << email
            << ", Phone: " << phone << ", Address: " << address << "\n";
    }
};

class Course {
private:
    string courseID;
    string courseName, courseInstructor;
    int courseCredits;
    Course* left;
    Course* right;
    unordered_map<string, Course*> prerequisites;

public:
    Course(string id, string name, string instructor, int credits)
        : courseID(id), courseName(name), courseInstructor(instructor), courseCredits(credits), left(nullptr), right(nullptr) {
    }

    string getCourseID() const { return courseID; }
    string getCourseName() const { return courseName; }
    Course* getLeft() const { return left; }
    Course* getRight() const { return right; }
    void setLeft(Course* leftNode) { left = leftNode; }
    void setRight(Course* rightNode) { right = rightNode; }

    void addPrerequisite(Course* prerequisite) {
        prerequisites[prerequisite->getCourseID()] = prerequisite;
    }

    unordered_map<string, Course*> getPrerequisites() const { return prerequisites; }

    void copyDataFrom(const Course* o) {
        courseID = o->courseID;
        courseName = o->courseName;
        courseInstructor = o->courseInstructor;
        courseCredits = o->courseCredits;
        prerequisites = o->prerequisites;
    }

    void display() const {
        cout << "Course ID: " << courseID << ", Name: " << courseName << ", Instructor: "
            << courseInstructor << ", Credits: " << courseCredits << "\n";
    }
};

class Enrollment {
protected:
    int studentID;
    string courseID;
    bool completed;
    Enrollment* prev;
    Enrollment* next;

public:
    Enrollment(int studentID, string courseID)
        : studentID(studentID), courseID(courseID), completed(false), prev(nullptr), next(nullptr) {
    }

    int getStudentID() const { return studentID; }
    string getCourseID() const { return courseID; }
    bool isCompleted() const { return completed; }
    void setCompleted(bool c) { completed = c; }
    Enrollment* getPrev() const { return prev; }
    Enrollment* getNext() const { return next; }
    void setPrev(Enrollment* prevNode) { prev = prevNode; }
    void setNext(Enrollment* nextNode) { next = nextNode; }

    void display() const {
        cout << "Student ID: " << studentID << ", Course ID: " << courseID
            << (completed ? " (completed)" : " (in progress)") << "\n";
    }
};

class WaitlistNode {
private:
    int studentID;
    string studentName, studentEmail;
    WaitlistNode* next;

public:
    WaitlistNode(int id, string name, string email) : studentID(id), studentName(name), studentEmail(email), next(nullptr) {}

    int getStudentID() const { return studentID; }
    string getStudentName() const { return studentName; }
    string getStudentEmail() const { return studentEmail; }
    WaitlistNode* getNext() const { return next; }
    void setNext(WaitlistNode* nextNode) { next = nextNode; }
};

Student* studentHead = nullptr;
Course* courseRoot = nullptr;
Enrollment* enrollmentHead = nullptr;
WaitlistNode* waitlistFront = nullptr;
WaitlistNode* waitlistRear = nullptr;
unordered_map<string, Course*> courseHashTable;

void addStudent();
void deleteStudent();
void displayStudents();
void searchStudentByID();

void addCourse();
void dropCourse();
Course* removeCourse(Course* root, string courseID);
void displayCourses(Course* root);

void addEnrollment();
void viewEnrollment();
void completeEnrollment();

void enqueueWaitlist(string studentName, string studentEmail);
void dequeueWaitlist();
void displayWaitlist();

bool validatePrerequisites(int studentID, string courseID) {
    stack<string> prerequisitesStack;
    auto it = courseHashTable.find(courseID);
    if (it == courseHashTable.end()) { cout << "Course not found.\n"; return false; }
    Course* course = it->second;

    for (const auto& pair : course->getPrerequisites()) {
        prerequisitesStack.push(pair.first);
    }

    Enrollment* current = enrollmentHead;
    unordered_map<string, bool> completedCourses;

    while (current) {
        if (current->getStudentID() == studentID && current->isCompleted()) {
            completedCourses[current->getCourseID()] = true;
        }
        current = current->getNext();
    }

    while (!prerequisitesStack.empty()) {
        string prerequisiteID = prerequisitesStack.top();
        prerequisitesStack.pop();
        if (completedCourses.find(prerequisiteID) == completedCourses.end()) {
            cout << "Student has not completed the prerequisite: " << prerequisiteID << "\n";
            return false;
        }
    }
    return true;
}

void addStudent() {
    int id;
    string name, email, phone, address, password;
    cout << "Enter Student ID: "; cin >> id;
    cout << "Enter Name: "; cin.ignore(); getline(cin, name);
    cout << "Enter Email: "; getline(cin, email);
    cout << "Enter Phone: "; getline(cin, phone);
    cout << "Enter Address: "; getline(cin, address);
    cout << "Enter Password: "; getline(cin, password);

    Student* newStudent = new Student(id, name, email, phone, address, password);
    newStudent->setNext(studentHead);
    studentHead = newStudent;
    cout << "Student added successfully.\n";
}

void deleteStudent() {
    int id;
    cout << "Enter Student ID to delete: "; cin >> id;
    Student* current = studentHead;
    Student* prev = nullptr;

    while (current && current->getId() != id) {
        prev = current;
        current = current->getNext();
    }

    if (!current) {
        cout << "Student not found.\n";
        return;
    }

    if (!prev) {
        studentHead = current->getNext();
    }
    else {
        prev->setNext(current->getNext());
    }
    delete current;
    cout << "Student deleted successfully.\n";
}

void displayStudents() {
    Student* current = studentHead;
    while (current) {
        current->display();
        current = current->getNext();
    }
}

void searchStudentByID() {
    int id;
    cout << "Enter Student ID to search: ";
    cin >> id;

    Student* current = studentHead;
    while (current) {
        if (current->getId() == id) {
            cout << "Student found:\n";
            current->display();
            return;
        }
        current = current->getNext();
    }

    cout << "Student with ID " << id << " not found.\n";
}

Course* insertCourse(Course* root, string id, string name, string instructor, int credits) {
    if (!root) {
        Course* node = new Course(id, name, instructor, credits);
        courseHashTable[id] = node;
        return node;
    }
    if (id < root->getCourseID()) root->setLeft(insertCourse(root->getLeft(), id, name, instructor, credits));
    else root->setRight(insertCourse(root->getRight(), id, name, instructor, credits));
    return root;
}

void addCourse() {
    string courseID, courseName, courseInstructor;
    int courseCredits;
    cout << "Enter Course ID (alphanumeric): "; cin >> courseID;
    cout << "Enter Course Name: "; cin.ignore(); getline(cin, courseName);
    cout << "Enter Course Instructor: "; getline(cin, courseInstructor);
    cout << "Enter Course Credits: "; cin >> courseCredits;

    courseRoot = insertCourse(courseRoot, courseID, courseName, courseInstructor, courseCredits);

    cout << "Course added successfully.\n";
}

Course* removeCourse(Course* root, string courseID) {
    if (!root) return root;

    if (courseID < root->getCourseID()) {
        root->setLeft(removeCourse(root->getLeft(), courseID));
    }
    else if (courseID > root->getCourseID()) {
        root->setRight(removeCourse(root->getRight(), courseID));
    }
    else {
        if (!root->getLeft()) {
            Course* temp = root->getRight();
            delete root;
            return temp;
        }
        else if (!root->getRight()) {
            Course* temp = root->getLeft();
            delete root;
            return temp;
        }

        Course* succ = root->getRight();
        while (succ->getLeft()) succ = succ->getLeft();
        root->copyDataFrom(succ);
        courseHashTable[root->getCourseID()] = root;
        root->setRight(removeCourse(root->getRight(), succ->getCourseID()));
    }
    return root;
}

void dropCourse() {
    string courseID;
    cout << "Enter Course Code (alphanumeric) to drop: "; cin >> courseID;

    if (courseHashTable.find(courseID) == courseHashTable.end()) {
        cout << "Course not found. Please add the course first.\n";
        return;
    }

    courseRoot = removeCourse(courseRoot, courseID);
    courseHashTable.erase(courseID);
    cout << "Course " << courseID << " dropped successfully.\n";
}

void displayCourses(Course* root) {
    if (!root) return;
    displayCourses(root->getLeft());
    root->display();
    displayCourses(root->getRight());
}

void addEnrollment() {
    int studentID;
    string courseID;
    cout << "Enter Student ID: "; cin >> studentID;
    cout << "Enter Course Code (alphanumeric): "; cin >> courseID;

    if (validatePrerequisites(studentID, courseID)) {
        Enrollment* newEnrollment = new Enrollment(studentID, courseID);
        if (!enrollmentHead) {
            enrollmentHead = newEnrollment;
        }
        else {
            Enrollment* temp = enrollmentHead;
            while (temp && temp->getNext()) {
                temp = temp->getNext();
            }
            if (temp) {
                temp->setNext(newEnrollment);
                newEnrollment->setPrev(temp);
            }
        }
        cout << "Enrollment added successfully.\n";
    }
    else {
        cout << "Prerequisites not met, enrollment failed.\n";
    }
}

void completeEnrollment() {
    int studentID;
    string courseID;
    cout << "Enter Student ID: "; cin >> studentID;
    cout << "Enter Course Code (alphanumeric): "; cin >> courseID;

    for (Enrollment* e = enrollmentHead; e; e = e->getNext()) {
        if (e->getStudentID() == studentID && e->getCourseID() == courseID) {
            e->setCompleted(true);
            cout << "Enrollment marked completed.\n";
            return;
        }
    }
    cout << "Enrollment not found.\n";
}

void viewEnrollment() {
    int studentID;
    cout << "Enter Student ID to view enrollment history: "; cin >> studentID;

    Enrollment* temp = enrollmentHead;
    while (temp) {
        if (temp->getStudentID() == studentID) {
            temp->display();
        }
        temp = temp->getNext();
    }
}

void enqueueWaitlist(string studentName, string studentEmail) {
    WaitlistNode* newNode = new WaitlistNode(0, studentName, studentEmail);
    if (!waitlistRear) {
        waitlistFront = waitlistRear = newNode;
    }
    else {
        waitlistRear->setNext(newNode);
        waitlistRear = newNode;
    }
    cout << "Student " << studentName << " (" << studentEmail << ") added to waitlist successfully.\n";
}

void dequeueWaitlist() {
    if (!waitlistFront) {
        cout << "Waitlist is empty.\n";
        return;
    }
    WaitlistNode* temp = waitlistFront;
    waitlistFront = waitlistFront->getNext();

    if (!waitlistFront) {
        waitlistRear = nullptr;
    }

    if (temp) {
        cout << "Student " << temp->getStudentName() << " (" << temp->getStudentEmail() << ") removed from waitlist.\n";
        delete temp;
    }
}

void displayWaitlist() {
    WaitlistNode* temp = waitlistFront;
    int count = 1;
    while (temp) {
        cout << count++ << ". Name: " << temp->getStudentName() << ", Email: " << temp->getStudentEmail() << "\n";
        temp = temp->getNext();
    }
}

int main() {
    int choice;
    do {
        cout << "\n=== Student Course Management System ===\n";
        cout << "1. Add Student\n";
        cout << "2. Delete Student\n";
        cout << "3. Display Students\n";
        cout << "4. Search Student by ID\n";
        cout << "5. Add Course\n";
        cout << "6. Drop Course\n";
        cout << "7. Display Courses\n";
        cout << "8. Add Enrollment\n";
        cout << "9. View Enrollment History\n";
        cout << "10. Add to Waitlist\n";
        cout << "11. Remove from Waitlist\n";
        cout << "12. Display Waitlist\n";
        cout << "13. Mark Enrollment Completed\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addStudent();
            break;
        case 2:
            deleteStudent();
            break;
        case 3:
            displayStudents();
            break;
        case 4:
            searchStudentByID();
            break;
        case 5:
            addCourse();
            break;
        case 6:
            dropCourse();
            break;
        case 7:
            displayCourses(courseRoot);
            break;
        case 8:
            addEnrollment();
            break;
        case 9:
            viewEnrollment();
            break;
        case 10: {
            string name, email;
            cout << "Enter Student Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter Student Email: ";
            getline(cin, email);
            enqueueWaitlist(name, email);
            break;
        }
        case 11:
            dequeueWaitlist();
            break;
        case 12:
            displayWaitlist();
            break;
        case 13:
            completeEnrollment();
            break;
        case 0:
            cout << "Exiting the system. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}