#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <unordered_map>  // Provides faster course lookups using a hash table.
#include <unordered_set>  // Helps identify duplicate courses and prerequisites.
#include <queue>          // Manages available courses during topological sorting.
#include <functional>     // Supports ordering courses in the priority queue.
#include <chrono>         // Measures BST and hash table search performance.
#include <algorithm>      // Sorts course numbers and available CSV files.
#include <stdexcept>      // Handles invalid menu selections.
#include <filesystem>     // Finds available CSV files in the working directory.

using namespace std;
namespace fs = std::filesystem;

// Holds the information for each course, including any
// prerequisites that need to be completed first.
struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;
};

// Each node holds a course and connects it to the left
// and right branches of the binary search tree.
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& c) : course(c), left(nullptr), right(nullptr) {}
};

// The original binary search tree is kept because it
// already handles displaying courses in alphanumeric order.
// It also provides a comparison against the hash table.
class BinarySearchTree {
private:
    Node* root;

    // Add courses based on their course numbers.
    // Smaller values go left, and larger values go right.
    Node* insert(Node* node, const Course& course) {
        if (node == nullptr) {
            return new Node(course);
        }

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

    // Work through the tree in order so the course list
    // is displayed alphabetically by course number.
    void inOrder(Node* node) const {
        if (node == nullptr) return;

        inOrder(node->left);

        cout << node->course.courseNumber << ", "
            << node->course.title << endl;

        inOrder(node->right);
    }

    // Search the tree by comparing course numbers.
    // How quickly this works depends on how balanced
    // the tree is when the courses are inserted.
    const Course* search(Node* node, const string& courseNumber) const {
        if (node == nullptr) return nullptr;

        if (courseNumber == node->course.courseNumber) {
            return &(node->course);
        }

        if (courseNumber < node->course.courseNumber) {
            return search(node->left, courseNumber);
        }

        return search(node->right, courseNumber);
    }

    // Remove the nodes when the tree is cleared to
    // avoid leaving allocated memory behind.
    void destroy(Node* node) {
        if (node == nullptr) return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(nullptr) {}

    // Prevent accidental copies of the tree's pointers.
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    ~BinarySearchTree() {
        Clear();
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

    const Course* Search(const string& courseNumber) const {
        return search(root, courseNumber);
    }
};

// Remove extra spaces from the beginning and end of input.
string trim(const string& s) {
    size_t start = 0;

    while (start < s.size() &&
        isspace(static_cast<unsigned char>(s[start]))) {
        start++;
    }

    if (start == s.size()) return "";

    size_t end = s.size() - 1;

    while (end > start &&
        isspace(static_cast<unsigned char>(s[end]))) {
        end--;
    }

    return s.substr(start, end - start + 1);
}

// Convert course numbers to uppercase so lowercase
// input doesn't cause searches to fail.
string toUpper(const string& s) {
    string out = s;

    for (char& ch : out) {
        ch = static_cast<char>(
            toupper(static_cast<unsigned char>(ch))
            );
    }

    return out;
}

// Split a line from the CSV file into its separate fields.
// The first two fields contain the course number and title.
// Anything after that is treated as a prerequisite.
vector<string> splitCSVLine(const string& line) {
    vector<string> parts;
    string token;
    stringstream ss(line);

    while (getline(ss, token, ',')) {
        parts.push_back(trim(token));
    }

    return parts;
}

// This class handles the new hash table and prerequisite graph.
// The hash table makes course searches faster on average,
// while the graph checks relationships between courses.
class CourseManager {
private:
    unordered_map<string, Course> courseTable;

    // Each course points to the courses it requires first.
    unordered_map<string, vector<string>> prerequisiteGraph;

    vector<string> missingPrerequisites;

    // Follow the prerequisites for each course to see whether
    // the search returns to a course that's already being checked.
    // If that happens, there's a circular dependency.
    bool detectCycleDFS(
        const string& courseNumber,
        unordered_map<string, int>& states
    ) const {
        // 0 = not checked, 1 = currently checking, 2 = finished.
        states[courseNumber] = 1;

        auto graphEntry = prerequisiteGraph.find(courseNumber);

        if (graphEntry != prerequisiteGraph.end()) {
            for (const string& prereq : graphEntry->second) {

                // Missing courses are checked separately,
                // so they can be skipped during cycle detection.
                if (courseTable.find(prereq) == courseTable.end()) {
                    continue;
                }

                // Finding a course that's already being checked
                // means the prerequisites have formed a circle.
                if (states[prereq] == 1) {
                    return true;
                }

                // Keep following prerequisites that haven't been visited.
                if (states[prereq] == 0) {
                    if (detectCycleDFS(prereq, states)) {
                        return true;
                    }
                }
            }
        }

        // This course and its prerequisites have been checked.
        states[courseNumber] = 2;
        return false;
    }

public:
    // Clear the stored courses and graph when loading new data.
    void Clear() {
        courseTable.clear();
        prerequisiteGraph.clear();
        missingPrerequisites.clear();
    }

    // Add each course to both the hash table and graph.
    // Don't add a course if its number already exists.
    bool AddCourse(const Course& course) {
        if (courseTable.find(course.courseNumber) != courseTable.end()) {
            return false;
        }

        courseTable[course.courseNumber] = course;
        prerequisiteGraph[course.courseNumber] = course.prerequisites;

        return true;
    }

    // Find a course using its number as the hash table key.
    // Hash tables provide O(1) average lookup time.
    const Course* Search(const string& courseNumber) const {
        auto it = courseTable.find(courseNumber);

        if (it == courseTable.end()) {
            return nullptr;
        }

        return &(it->second);
    }

    // Return the available course numbers in alphanumeric order.
    // This gives the selection menu a consistent order while
    // keeping the hash table responsible for retrieving courses.
    vector<string> GetCourseNumbers() const {
        vector<string> courseNumbers;

        for (const auto& entry : courseTable) {
            courseNumbers.push_back(entry.first);
        }

        sort(courseNumbers.begin(), courseNumbers.end());

        return courseNumbers;
    }

    // Check whether every prerequisite listed in the file
    // actually exists. This happens after loading all courses
    // because they might not be listed in prerequisite order.
    void ValidatePrerequisites() {
        missingPrerequisites.clear();

        for (const auto& entry : courseTable) {
            const Course& course = entry.second;

            for (const string& prereq : course.prerequisites) {
                if (courseTable.find(prereq) == courseTable.end()) {
                    missingPrerequisites.push_back(
                        course.courseNumber +
                        " requires missing course " + prereq
                    );
                }
            }
        }

        // Sort the warnings so they're easier to follow.
        sort(missingPrerequisites.begin(), missingPrerequisites.end());

        for (const string& warning : missingPrerequisites) {
            cout << "Warning: " << warning << endl;
        }
    }

    bool HasMissingPrerequisites() const {
        return !missingPrerequisites.empty();
    }

    // Use depth-first search to check for circular prerequisites.
    // Every course needs to be checked because some groups of
    // courses might not be connected to the others.
    bool HasCycle() const {
        unordered_map<string, int> states;

        for (const auto& entry : courseTable) {
            states[entry.first] = 0;
        }

        for (const auto& entry : courseTable) {
            if (states[entry.first] == 0) {
                if (detectCycleDFS(entry.first, states)) {
                    return true;
                }
            }
        }

        return false;
    }

    // Build a course sequence where prerequisites always
    // appear before the courses that depend on them.
    vector<string> GenerateCourseSequence() const {
        vector<string> sequence;

        // A reliable sequence can't be created if courses
        // are missing or circular dependencies exist.
        if (HasMissingPrerequisites() || HasCycle()) {
            return sequence;
        }

        unordered_map<string, int> inDegree;
        unordered_map<string, vector<string>> dependents;

        // Count each course's prerequisites and keep track
        // of which courses depend on it.
        for (const auto& entry : courseTable) {
            const Course& course = entry.second;

            inDegree[course.courseNumber] =
                static_cast<int>(course.prerequisites.size());

            for (const string& prereq : course.prerequisites) {
                dependents[prereq].push_back(course.courseNumber);
            }
        }

        // Start with courses that have no prerequisites.
        // Using a priority queue also keeps available
        // courses in alphanumeric order.
        priority_queue<
            string,
            vector<string>,
            greater<string>
        > availableCourses;

        for (const auto& entry : inDegree) {
            if (entry.second == 0) {
                availableCourses.push(entry.first);
            }
        }

        // Work through the available courses one at a time.
        // Each time a course is completed, check whether
        // that makes another course available.
        while (!availableCourses.empty()) {
            string current = availableCourses.top();
            availableCourses.pop();

            sequence.push_back(current);

            for (const string& dependent : dependents[current]) {
                inDegree[dependent]--;

                if (inDegree[dependent] == 0) {
                    availableCourses.push(dependent);
                }
            }
        }

        // Every course should be included if the graph is valid.
        if (sequence.size() != courseTable.size()) {
            sequence.clear();
        }

        return sequence;
    }

    // Display the completed sequence with course titles.
    // This is a valid prerequisite order, not a full
    // semester-by-semester academic schedule.
    void PrintCourseSequence() const {
        if (HasMissingPrerequisites()) {
            cout << "Cannot generate a sequence because "
                << "some prerequisites are missing." << endl;
            return;
        }

        if (HasCycle()) {
            cout << "Cannot generate a sequence because "
                << "circular prerequisites were found." << endl;
            return;
        }

        vector<string> sequence = GenerateCourseSequence();

        if (sequence.empty()) {
            cout << "No valid course sequence is available." << endl;
            return;
        }

        cout << "\nSuggested Course Completion Order:" << endl;

        int position = 1;

        for (const string& courseNumber : sequence) {
            const Course* course = Search(courseNumber);

            cout << position << ". "
                << course->courseNumber << ", "
                << course->title << endl;

            position++;
        }

        cout << "\nThis order satisfies the listed prerequisites."
            << endl;
        cout << "It is not a semester-by-semester schedule."
            << endl;
    }

    // Run the same searches through both structures to
    // compare their performance. Since the course list
    // is small, repeat the searches for more useful results.
    void ComparePerformance(const BinarySearchTree& bst) const {
        if (courseTable.empty()) {
            cout << "No courses are loaded." << endl;
            return;
        }

        vector<string> courseNumbers;

        for (const auto& entry : courseTable) {
            courseNumbers.push_back(entry.first);
        }

        sort(courseNumbers.begin(), courseNumbers.end());

        const int repetitions = 100000;

        size_t bstMatches = 0;
        size_t hashMatches = 0;

        // First, time the searches using the original BST.
        auto bstStart = chrono::steady_clock::now();

        for (int i = 0; i < repetitions; i++) {
            for (const string& number : courseNumbers) {
                if (bst.Search(number) != nullptr) {
                    bstMatches++;
                }
            }
        }

        auto bstEnd = chrono::steady_clock::now();

        // Run the same searches again using the hash table.
        auto hashStart = chrono::steady_clock::now();

        for (int i = 0; i < repetitions; i++) {
            for (const string& number : courseNumbers) {
                if (Search(number) != nullptr) {
                    hashMatches++;
                }
            }
        }

        auto hashEnd = chrono::steady_clock::now();

        // Convert the results to milliseconds so they're
        // easier to compare.
        double bstTime =
            chrono::duration<double, milli>(bstEnd - bstStart).count();

        double hashTime =
            chrono::duration<double, milli>(hashEnd - hashStart).count();

        cout << "\nSearch Performance Comparison" << endl;
        cout << "Courses tested: " << courseNumbers.size() << endl;
        cout << "Search repetitions: " << repetitions << endl;
        cout << "Binary Search Tree: " << bstTime << " ms" << endl;
        cout << "Hash Table: " << hashTime << " ms" << endl;

        cout << "\nSuccessful BST searches: " << bstMatches << endl;
        cout << "Successful hash searches: " << hashMatches << endl;

        // Include Big O to explain the differences
        // between these approaches.
        cout << "\nTime Complexity:" << endl;
        cout << "BST: O(log n) when balanced, O(n) worst case."
            << endl;
        cout << "Hash Table: O(1) average, O(n) worst case."
            << endl;

        cout << "\nThese results are based on the loaded data "
            << "and may vary between runs." << endl;
    }
};

// Find CSV files in the program's current working directory.
// This lets the user select a file instead of typing its name.
// A manual path option is also available for other folders.
string selectCSVFile() {
    vector<fs::path> csvFiles;

    cout << "\nLooking for CSV files..." << endl;

    try {
        // Check the working directory for regular CSV files.
        // Other file types are ignored.
        for (const auto& entry : fs::directory_iterator(
            fs::current_path())) {

            if (!entry.is_regular_file()) {
                continue;
            }

            string extension =
                toUpper(entry.path().extension().string());

            if (extension == ".CSV") {
                csvFiles.push_back(entry.path());
            }
        }
    }
    catch (const fs::filesystem_error& error) {
        cout << "Could not search the current folder: "
            << error.what() << endl;
    }

    // Sort the filenames so the menu stays consistent.
    sort(csvFiles.begin(), csvFiles.end(),
        [](const fs::path& a, const fs::path& b) {
            return a.filename().string() <
                b.filename().string();
        });

    cout << "\nSelect a Course Data File" << endl;
    cout << "-------------------------" << endl;

    if (csvFiles.empty()) {
        cout << "No CSV files found in the current folder."
            << endl;
    }
    else {
        for (size_t i = 0; i < csvFiles.size(); i++) {
            cout << i + 1 << ". "
                << csvFiles[i].filename().string() << endl;
        }
    }

    // Give the user another way to load a file if it
    // isn't in the same folder as the running program.
    size_t manualOption = csvFiles.size() + 1;

    cout << manualOption << ". Enter a File Path" << endl;
    cout << "0. Cancel" << endl;

    while (true) {
        cout << "\nEnter your selection: ";

        string input;

        if (!getline(cin, input)) {
            return "";
        }

        input = trim(input);

        size_t position = 0;
        int choice = -1;

        // Make sure the user enters a valid menu number.
        try {
            choice = stoi(input, &position);

            if (position != input.size()) {
                throw invalid_argument("Invalid selection");
            }
        }
        catch (...) {
            cout << "Please enter one of the numbers shown."
                << endl;
            continue;
        }

        if (choice == 0) {
            cout << "File selection canceled." << endl;
            return "";
        }

        // Return the selected file's full path to avoid
        // requiring the user to type its name correctly.
        if (choice > 0 &&
            static_cast<size_t>(choice) <= csvFiles.size()) {

            return csvFiles[choice - 1].string();
        }

        if (choice > 0 &&
            static_cast<size_t>(choice) == manualOption) {

            cout << "Enter the full CSV file path: ";

            string filename;

            if (!getline(cin, filename)) {
                return "";
            }

            filename = trim(filename);

            // Allow paths copied with surrounding quotes.
            if (filename.size() >= 2 &&
                filename.front() == '"' &&
                filename.back() == '"') {

                filename = filename.substr(
                    1, filename.size() - 2
                );
            }

            if (filename.empty()) {
                cout << "No file path was entered." << endl;
                continue;
            }

            return filename;
        }

        cout << "That isn't a valid selection. Try again."
            << endl;
    }
}

// Read the course file and check its records before replacing
// anything that's already loaded. This prevents a bad file
// from causing the previous course information to be lost.
bool loadCoursesFromFile(
    const string& filename,
    BinarySearchTree& bst,
    CourseManager& manager
) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open file '" << filename << "'."
            << endl;
        return false;
    }

    vector<Course> courses;
    unordered_set<string> courseNumbers;

    string line;
    int lineNumber = 0;
    bool hasErrors = false;

    while (getline(file, line)) {
        lineNumber++;
        line = trim(line);

        if (line.empty()) continue;

        vector<string> fields = splitCSVLine(line);

        // Every course needs at least a number and title.
        // Skip records that don't have both.
        if (fields.size() < 2 ||
            fields[0].empty() ||
            fields[1].empty()) {

            cout << "Error: Invalid course record on line "
                << lineNumber << "." << endl;

            hasErrors = true;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(fields[0]);
        course.title = fields[1];

        // Duplicate course numbers could cause conflicting
        // information, so don't allow them in the same file.
        if (!courseNumbers.insert(course.courseNumber).second) {
            cout << "Error: Duplicate course "
                << course.courseNumber << " on line "
                << lineNumber << "." << endl;

            hasErrors = true;
            continue;
        }

        unordered_set<string> seenPrerequisites;

        // Everything after the title is a prerequisite.
        // Check that the same one isn't listed twice.
        for (size_t i = 2; i < fields.size(); i++) {
            string prereq = toUpper(fields[i]);

            if (prereq.empty()) continue;

            if (!seenPrerequisites.insert(prereq).second) {
                cout << "Error: Duplicate prerequisite "
                    << prereq << " for "
                    << course.courseNumber << "." << endl;

                hasErrors = true;
                continue;
            }

            course.prerequisites.push_back(prereq);
        }

        courses.push_back(course);
    }

    // If the file has invalid records, leave the existing
    // course data alone and allow another file to be selected.
    if (hasErrors || courses.empty()) {
        cout << "File was not loaded. Please correct the data."
            << endl;
        return false;
    }

    // Now that the records have passed the initial checks,
    // replace the old data in both structures.
    bst.Clear();
    manager.Clear();

    for (const Course& course : courses) {
        bst.Insert(course);
        manager.AddCourse(course);
    }

    cout << courses.size() << " courses loaded." << endl;

    // Check the prerequisite relationships after every
    // course has been added.
    manager.ValidatePrerequisites();

    if (manager.HasCycle()) {
        cout << "Warning: Circular prerequisites were detected."
            << endl;
    }
    else {
        cout << "No circular prerequisites detected." << endl;
    }

    return true;
}

// Show the selected course and its prerequisites.
// The hash table now handles these searches instead
// of relying on the original binary search tree.
void printCourseInfo(
    const CourseManager& manager,
    const string& inputCourseNumber
) {
    string courseNumber = toUpper(trim(inputCourseNumber));
    const Course* course = manager.Search(courseNumber);

    if (course == nullptr) {
        cout << "Course not found: " << courseNumber << endl;
        return;
    }

    cout << course->courseNumber << ", "
        << course->title << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites:" << endl;

    for (const string& prereqNum : course->prerequisites) {
        const Course* prereqCourse = manager.Search(prereqNum);

        if (prereqCourse != nullptr) {
            cout << "  " << prereqCourse->courseNumber
                << ", " << prereqCourse->title << endl;
        }
        else {
            cout << "  " << prereqNum
                << " (course not found)" << endl;
        }
    }
}

// Let users browse the available courses or enter a course
// number directly. Both options still use the hash table
// to retrieve the selected course's information.
void searchCourseMenu(const CourseManager& manager) {
    while (true) {
        cout << "\nSearch for a Course" << endl;
        cout << "-------------------" << endl;
        cout << "1. Select from Course List" << endl;
        cout << "2. Enter Course Number" << endl;
        cout << "0. Return to Main Menu" << endl;
        cout << "\nEnter your selection: ";

        string input;

        if (!getline(cin, input)) {
            return;
        }

        input = trim(input);

        int choice = -1;
        size_t position = 0;

        // Reject invalid entries without leaving the search menu.
        try {
            choice = stoi(input, &position);

            if (position != input.size()) {
                throw invalid_argument("Invalid selection");
            }
        }
        catch (...) {
            cout << "Please enter one of the numbers shown."
                << endl;
            continue;
        }

        if (choice == 0) {
            return;
        }
        else if (choice == 1) {
            // Get the course numbers in order so the numbered
            // list stays consistent each time it is displayed.
            vector<string> courseNumbers = manager.GetCourseNumbers();

            // Keep the course list available after displaying
            // a course so another selection can be made.
            while (true) {
                cout << "\nAvailable Courses" << endl;
                cout << "-----------------" << endl;

                for (size_t i = 0; i < courseNumbers.size(); i++) {
                    const Course* course = manager.Search(courseNumbers[i]);

                    if (course != nullptr) {
                        cout << i + 1 << ". "
                            << course->courseNumber << " - "
                            << course->title << endl;
                    }
                }

                cout << "0. Return to Search Menu" << endl;
                cout << "\nSelect a course: ";

                string selection;

                if (!getline(cin, selection)) {
                    return;
                }

                selection = trim(selection);

                int courseChoice = -1;
                size_t coursePosition = 0;

                // Make sure the selection matches a course
                // number shown in the list.
                try {
                    courseChoice = stoi(selection, &coursePosition);

                    if (coursePosition != selection.size()) {
                        throw invalid_argument("Invalid selection");
                    }
                }
                catch (...) {
                    cout << "Please enter a valid course selection."
                        << endl;
                    continue;
                }

                if (courseChoice == 0) {
                    break;
                }

                if (courseChoice > 0 &&
                    static_cast<size_t>(courseChoice) <= courseNumbers.size()) {

                    // Use the selected course number as the
                    // key for the hash table lookup.
                    cout << endl;
                    printCourseInfo(
                        manager,
                        courseNumbers[courseChoice - 1]
                    );

                    // Only accept Enter or 0 after displaying a
                    // course. Invalid input repeats the same prompt
                    // instead of returning to the course list.
                    while (true) {
                        cout << "\nPress Enter to return to Available Courses"
                            << " or enter 0 for the Main Menu: ";

                        string nextSelection;

                        if (!getline(cin, nextSelection)) {
                            return;
                        }

                        if (nextSelection.empty()) {
                            break;
                        }

                        if (trim(nextSelection) == "0") {
                            return;
                        }

                        cout << "Invalid selection. Please try again."
                            << endl;
                    }

                    // Enter returns to the available course list.
                    continue;
                }

                cout << "That isn't a valid course selection."
                    << endl;
            }
        }
        else if (choice == 2) {
            // Keep direct searches available for larger course
            // catalogs, where entering a known course number is
            // faster than scrolling through a long list.
            while (true) {
                cout << "\nEnter the course number: ";

                string courseNumber;

                if (!getline(cin, courseNumber)) {
                    return;
                }

                cout << endl;
                printCourseInfo(manager, courseNumber);

                // Allow another lookup without reopening the search
                // menu.
                while (true) {
                    cout << "\nPress Enter to search for another course"
                        << " or enter 0 for the Main Menu: ";

                    string nextSelection;

                    if (!getline(cin, nextSelection)) {
                        return;
                    }

                    if (nextSelection.empty()) {
                        break;
                    }

                    if (trim(nextSelection) == "0") {
                        return;
                    }

                    cout << "Invalid selection. Please try again."
                        << endl;
                }

                // Enter starts another manual hash table lookup.
            }
        }
        else {
            cout << "That isn't a valid selection. Try again."
                << endl;
        }
    }
}

// Wait for Enter before returning to the main menu.
// Invalid input repeats the original prompt so the
// navigation instructions remain consistent.
void pauseForMenu() {
    string input;

    while (true) {
        cout << "\nPress Enter to return to the main menu...";

        if (!getline(cin, input)) {
            return;
        }

        if (input.empty()) {
            return;
        }

        cout << "Invalid selection. Please try again." << endl;
    }
}

// Keptthe original course planner options and added
// the new course sequencing and performance features.
void printMenu() {
    cout << "\n1. Load Course Data" << endl;
    cout << "2. Print Course List" << endl;
    cout << "3. Search for a Course" << endl;
    cout << "4. Generate Course Sequence" << endl;
    cout << "5. Compare Search Performance" << endl;
    cout << "6. Exit" << endl;
}

int main() {
    cout << "Welcome to the ABCU Course Planner!" << endl;

    // Both structures hold the same courses, but they're
    // used for different parts of the application.
    BinarySearchTree bst;
    CourseManager manager;

    bool isLoaded = false;

    while (true) {
        printMenu();
        cout << "\nWhat would you like to do? ";

        string choiceLine;

        if (!getline(cin, choiceLine)) {
            break;
        }

        choiceLine = trim(choiceLine);

        int choice = -1;

        // Make sure the entire entry is a valid number.
        // This also catches entries like "3abc".
        try {
            size_t position = 0;
            choice = stoi(choiceLine, &position);

            if (position != choiceLine.size()) {
                throw invalid_argument("Invalid menu selection");
            }
        }
        catch (...) {
            cout << "Invalid input. Please enter a menu number."
                << endl;
            continue;
        }

        if (choice == 1) {
            // Show the available CSV files instead of making
            // the user type the filename every time.
            string filename = selectCSVFile();

            if (!filename.empty()) {
                if (loadCoursesFromFile(filename, bst, manager)) {
                    isLoaded = true;
                    cout << "Data loaded successfully." << endl;
                }
            }

            pauseForMenu();
        }
        else if (choice == 6) {
            cout << "Thank you for using the course planner!"
                << endl;
            break;
        }
        else if (choice >= 2 && choice <= 5 && !isLoaded) {
            cout << "Please load the course data first "
                << "(Option 1)." << endl;
        }
        else if (choice == 2) {
            // The original BST still handles the ordered list.
            cout << "\nCourse List:" << endl;
            bst.PrintInOrder();
            pauseForMenu();
        }
        else if (choice == 3) {
            // Open the course search menu to browse or search for courses.
            searchCourseMenu(manager);
        }
        else if (choice == 4) {
            // Use the graph to find a valid course order.
            manager.PrintCourseSequence();
            pauseForMenu();
        }
        else if (choice == 5) {
            // Compare searching with the BST and hash table.
            manager.ComparePerformance(bst);
            pauseForMenu();
        }
        else {
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}