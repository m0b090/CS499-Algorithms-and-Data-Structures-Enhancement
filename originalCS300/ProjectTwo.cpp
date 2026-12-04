#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;
};

struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& c) : course(c), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    Node* root;

    Node* insert(Node* node, const Course& course) {
        if (node == nullptr) return new Node(course);

        if (course.courseNumber < node->course.courseNumber) {
            node->left = insert(node->left, course);
        }
        else if (course.courseNumber > node->course.courseNumber) {
            node->right = insert(node->right, course);
        }
        else {
            node->course = course;
        }
        return node;
    }

    void inOrder(Node* node) const {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.title << endl;
        inOrder(node->right);
    }

    Course* search(Node* node, const string& courseNumber) const {
        if (node == nullptr) return nullptr;

        if (courseNumber == node->course.courseNumber) return &(node->course);
        if (courseNumber < node->course.courseNumber) return search(node->left, courseNumber);
        return search(node->right, courseNumber);
    }

    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree() {
        destroy(root);
        root = nullptr;
    }

    void Clear() {
        destroy(root);
        root = nullptr;
    }

    void Insert(const Course& course) {
        root = insert(root, course);
    }

    void PrintInOrder() const {
        inOrder(root);
    }

    Course* Search(const string& courseNumber) const {
        return search(root, courseNumber);
    }
};

string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start]))) start++;

    if (start == s.size()) return "";

    size_t end = s.size() - 1;
    while (end > start && isspace(static_cast<unsigned char>(s[end]))) end--;

    return s.substr(start, end - start + 1);
}

string toUpper(const string& s) {
    string out = s;
    for (char& ch : out) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

vector<string> splitCSVLine(const string& line) {
    vector<string> parts;
    string token;
    stringstream ss(line);

    while (getline(ss, token, ',')) {
        parts.push_back(trim(token));
    }
    return parts;
}

bool loadCoursesFromFile(const string& filename, BinarySearchTree& bst) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file '" << filename << "'." << endl;
        return false;
    }

    string line;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;

        vector<string> fields = splitCSVLine(line);

        if (fields.size() < 2) {
            cout << "Warning: Skipping invalid line: " << line << endl;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(fields[0]);
        course.title = fields[1];

        for (size_t i = 2; i < fields.size(); i++) {
            string prereq = toUpper(fields[i]);
            if (!prereq.empty()) course.prerequisites.push_back(prereq);
        }

        bst.Insert(course);
    }

    return true;
}

void printCourseInfo(const BinarySearchTree& bst, const string& inputCourseNumber) {
    string courseNumber = toUpper(trim(inputCourseNumber));
    Course* course = bst.Search(courseNumber);

    if (course == nullptr) {
        cout << "Course not found: " << courseNumber << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->title << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites:" << endl;
    for (const string& prereqNum : course->prerequisites) {
        Course* prereqCourse = bst.Search(prereqNum);
        if (prereqCourse != nullptr) {
            cout << "  " << prereqCourse->courseNumber << ", " << prereqCourse->title << endl;
        }
        else {
            cout << "  " << prereqNum << " (title not found)" << endl;
        }
    }
}

void printMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
}

int main() {
    cout << "Welcome to the course planner." << endl;

    BinarySearchTree bst;
    bool isLoaded = false;

    while (true) {
        printMenu();
        cout << "What would you like to do? ";

        string choiceLine;
        getline(cin, choiceLine);
        choiceLine = trim(choiceLine);

        int choice = -1;
        try {
            choice = stoi(choiceLine);
        }
        catch (...) {
            cout << "Invalid input. Please enter a number." << endl << endl;
            continue;
        }

        if (choice == 1) {
            cout << "Enter the file name: ";
            string filename;
            getline(cin, filename);
            filename = trim(filename);

            bst.Clear();
            isLoaded = loadCoursesFromFile(filename, bst);

            if (isLoaded) {
                cout << "Data loaded successfully." << endl;
            }
            cout << endl;
        }
        else if (choice == 2) {
            if (!isLoaded) {
                cout << "Please load the data structure first (Option 1)." << endl << endl;
                continue;
            }
            cout << "Here is a sample schedule:" << endl;
            bst.PrintInOrder();
            cout << endl;
        }
        else if (choice == 3) {
            if (!isLoaded) {
                cout << "Please load the data structure first (Option 1)." << endl << endl;
                continue;
            }
            cout << "What course do you want to know about? ";
            string courseNumber;
            getline(cin, courseNumber);

            printCourseInfo(bst, courseNumber);
            cout << endl;
        }
        else if (choice == 9) {
            cout << "Thank you for using the course planner!" << endl;
            break;
        }
        else {
            cout << choice << " is not a valid option." << endl << endl;
        }
    }

    return 0;
}