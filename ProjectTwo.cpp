//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Noah Kersey
// Course      : CS 300 Data Structures and Algorithms
// Date        : December 2026
// Description : ABCU Advising Assistance Program. Reads the ABCU course data
//               file into Course objects stored in a binary search tree keyed
//               on the course number (the data structure recommended in
//               Project One). A menu lets an advisor load the data, print all
//               courses in alphanumeric order with an in-order traversal, and
//               look up one course with its prerequisites.
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

//============================================================================
// Course structure and shared helper functions (from Project One, Section 1)
//============================================================================

// One Course object holds the data from one line of the file
struct Course {
    string courseNumber;            // e.g., "CSCI300"
    string courseTitle;             // e.g., "Introduction to Algorithms"
    vector<string> prerequisites;   // zero or more course numbers
};

/**
 * Remove leading and trailing whitespace, including '\r' from
 * Windows (CRLF) line endings.
 */
string trim(const string& text) {
    size_t start = 0;
    size_t end = text.size();

    // Move past whitespace at the front
    while (start < end && isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    // Move back past whitespace at the end
    while (end > start && isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

/**
 * Convert every letter in a string to uppercase so course numbers
 * compare the same way no matter how the user types them.
 */
string toUpperCase(const string& text) {
    string result = text;
    for (size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

/**
 * Split one line of the file into trimmed tokens at each delimiter.
 * Trailing empty fields (such as the ",," at the end of a line) are
 * returned as empty strings and ignored later by createCourse.
 */
vector<string> splitLine(const string& line, char delimiter) {
    vector<string> tokens;
    string currentToken;

    for (size_t i = 0; i < line.size(); ++i) {
        if (line[i] == delimiter) {
            tokens.push_back(trim(currentToken));   // end of one field
            currentToken.clear();
        } else {
            currentToken += line[i];
        }
    }
    tokens.push_back(trim(currentToken));           // last field on the line
    return tokens;
}

/**
 * Build one Course from the tokens of one parsed line.
 */
Course createCourse(const vector<string>& tokens) {
    Course course;
    course.courseNumber = toUpperCase(tokens[0]);
    course.courseTitle = tokens[1];

    // Every token after the title is a prerequisite; skip empty fields
    for (size_t i = 2; i < tokens.size(); ++i) {
        if (!tokens[i].empty()) {
            course.prerequisites.push_back(toUpperCase(tokens[i]));
        }
    }
    return course;
}

//============================================================================
// Binary Search Tree (from Project One, Section 9)
//============================================================================

// Each node holds one course; smaller course numbers go left, larger go right
struct Node {
    Course course;
    Node* left;
    Node* right;

    // A new node starts as a leaf
    Node(const Course& aCourse) : course(aCourse), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    Node* root;     // nullptr when the tree is empty
    int nodeCount;  // number of courses stored

    void addNode(Node* node, const Course& course);
    void inOrder(Node* node) const;
    void destroyRecursive(Node* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();

    bool IsEmpty() const;
    int Size() const;
    void Insert(const Course& course);
    const Course* Search(const string& courseNumber) const;
    void PrintInOrder() const;
    void Clear();
};

// Start with an empty tree
BinarySearchTree::BinarySearchTree() : root(nullptr), nodeCount(0) {}

// Free every node when the tree goes out of scope
BinarySearchTree::~BinarySearchTree() {
    destroyRecursive(root);
    root = nullptr;
}

bool BinarySearchTree::IsEmpty() const {
    return root == nullptr;
}

int BinarySearchTree::Size() const {
    return nodeCount;
}

/**
 * Insert a course. If the tree is empty the course becomes the root;
 * otherwise addNode finds the correct leaf position.
 */
void BinarySearchTree::Insert(const Course& course) {
    if (root == nullptr) {
        root = new Node(course);
        ++nodeCount;
        return;
    }
    addNode(root, course);
}

/**
 * Recursive insert: walk left for a smaller course number and right
 * for a larger one until an empty child is found.
 */
void BinarySearchTree::addNode(Node* node, const Course& course) {
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
            ++nodeCount;
        } else {
            addNode(node->left, course);        // go left
        }
    } else if (course.courseNumber > node->course.courseNumber) {
        if (node->right == nullptr) {
            node->right = new Node(course);
            ++nodeCount;
        } else {
            addNode(node->right, course);       // go right
        }
    } else {
        node->course = course;                  // same course number: update
    }
}

/**
 * Search for a course by following one path down from the root.
 *
 * @return pointer to the stored course, or nullptr if it is not in the tree
 */
const Course* BinarySearchTree::Search(const string& courseNumber) const {
    Node* current = root;

    while (current != nullptr) {
        if (current->course.courseNumber == courseNumber) {
            return &(current->course);          // found
        } else if (courseNumber < current->course.courseNumber) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return nullptr;                             // not in the tree
}

/**
 * Print every course by visiting the left subtree, the node, then the
 * right subtree. This visits course numbers from smallest to largest.
 */
void BinarySearchTree::inOrder(Node* node) const {
    if (node == nullptr) {
        return;
    }
    inOrder(node->left);                        // smaller numbers first
    cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
    inOrder(node->right);                       // then larger numbers
}

void BinarySearchTree::PrintInOrder() const {
    inOrder(root);
}

/**
 * Delete a node only after both of its children have been deleted
 * (post-order), so no child pointer is lost.
 */
void BinarySearchTree::destroyRecursive(Node* node) {
    if (node == nullptr) {
        return;
    }
    destroyRecursive(node->left);
    destroyRecursive(node->right);
    delete node;
}

// Empty the tree and reset it so it can be loaded again
void BinarySearchTree::Clear() {
    destroyRecursive(root);
    root = nullptr;
    nodeCount = 0;
}

//============================================================================
// Loading the file (from Project One, Section 10)
//============================================================================

/**
 * Open, read, parse, and validate the course data file, then store one
 * Course per valid line in the binary search tree.
 *
 * Pass 1 reads every line, checks that it has a course number and title,
 * and inserts the course. Pass 2 checks that every prerequisite is itself
 * a course in the file.
 *
 * @return true if at least one course was loaded
 */
bool loadCourses(const string& fileName, BinarySearchTree& courseTree) {
    ifstream file(fileName.c_str());

    // Keep any data that was loaded earlier if the new file cannot be opened
    if (!file.is_open()) {
        cout << "Error: could not open file " << fileName << endl;
        return false;
    }

    courseTree.Clear();                     // start fresh when reloading

    vector<string> loadedNumbers;           // course numbers in file order
    vector<int> loadedLines;                // line each course came from
    string line;
    int lineNumber = 0;
    int errorCount = 0;

    // ---- Pass 1: read and parse every line, store each course ----
    while (getline(file, line)) {
        ++lineNumber;

        if (trim(line).empty()) {
            continue;                       // skip blank lines
        }

        vector<string> tokens = splitLine(line, ',');

        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Format error on line " << lineNumber
                 << ": a course needs at least a course number and title. Line skipped." << endl;
            ++errorCount;
        } else if (courseTree.Search(toUpperCase(tokens[0])) != nullptr) {
            cout << "Format error on line " << lineNumber << ": course " << tokens[0]
                 << " is listed more than once. Duplicate skipped." << endl;
            ++errorCount;
        } else {
            Course course = createCourse(tokens);   // one Course per line
            courseTree.Insert(course);
            loadedNumbers.push_back(course.courseNumber);
            loadedLines.push_back(lineNumber);
        }
    }
    file.close();

    // ---- Pass 2: every prerequisite must exist as a course ----
    for (size_t i = 0; i < loadedNumbers.size(); ++i) {
        const Course* course = courseTree.Search(loadedNumbers[i]);
        for (size_t j = 0; j < course->prerequisites.size(); ++j) {
            const string& prereqNumber = course->prerequisites[j];
            if (courseTree.Search(prereqNumber) == nullptr) {
                cout << "Warning on line " << loadedLines[i] << ": prerequisite "
                     << prereqNumber << " for " << course->courseNumber
                     << " is not a course in the file." << endl;
                ++errorCount;
            }
        }
    }

    if (courseTree.IsEmpty()) {
        cout << "No courses were loaded from " << fileName << "." << endl;
        return false;
    }

    cout << courseTree.Size() << " courses loaded from " << fileName << "." << endl;
    if (errorCount > 0) {
        cout << errorCount << " problem(s) found in the file; see the messages above." << endl;
    }
    return true;
}

//============================================================================
// Printing courses (from Project One, Section 11)
//============================================================================

/**
 * Print one course's number and title, then its prerequisites.
 * The prerequisite line lists the numbers (as in the sample output),
 * and each prerequisite is then listed again with its title.
 */
void searchCourse(const BinarySearchTree& courseTree, string courseNumber) {
    courseNumber = toUpperCase(trim(courseNumber));     // "csci400" matches "CSCI400"
    const Course* course = courseTree.Search(courseNumber);

    if (course == nullptr) {
        cout << "Course " << courseNumber << " was not found." << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->courseTitle << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    // Line 1: prerequisite numbers separated by commas
    cout << "Prerequisites: ";
    for (size_t i = 0; i < course->prerequisites.size(); ++i) {
        if (i > 0) {
            cout << ", ";
        }
        cout << course->prerequisites[i];
    }
    cout << endl;

    // Following lines: each prerequisite with its title
    for (size_t i = 0; i < course->prerequisites.size(); ++i) {
        const Course* prereq = courseTree.Search(course->prerequisites[i]);
        cout << "    ";
        if (prereq != nullptr) {
            cout << prereq->courseNumber << ", " << prereq->courseTitle << endl;
        } else {
            cout << course->prerequisites[i] << ", (title not found)" << endl;
        }
    }
}

/**
 * Print every course in alphanumeric order. No sort is needed because
 * an in-order traversal of the tree already visits the courses in order.
 */
void printCourseList(const BinarySearchTree& courseTree) {
    if (courseTree.IsEmpty()) {
        cout << "No courses are loaded. Load the data file first." << endl;
        return;
    }
    cout << "Here is a sample schedule:" << endl << endl;
    courseTree.PrintInOrder();              // already in order
}

//============================================================================
// Menu and main program (from Project One, Section 12)
//============================================================================

void displayMenu() {
    cout << endl;
    cout << "    1. Load Data Structure." << endl;
    cout << "    2. Print Course List." << endl;
    cout << "    3. Print Course." << endl;
    cout << "    9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

/**
 * Read one whole line of input. Returns false at end of input.
 */
bool readLine(string& input) {
    return static_cast<bool>(getline(cin, input));
}

/**
 * Convert menu input to a whole number.
 *
 * @return true only if the trimmed input is made entirely of digits
 */
bool parseMenuChoice(const string& input, int& choice) {
    string text = trim(input);
    if (text.empty() || text.size() > 9) {      // empty, or too long to be a menu option
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    choice = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        choice = choice * 10 + (text[i] - '0');
    }
    return true;
}

/**
 * Remove matching quotes around a file name, in case the user pastes
 * a quoted path such as "CS 300 ABCU_Advising_Program_Input.csv".
 */
string stripQuotes(const string& text) {
    string result = trim(text);
    if (result.size() >= 2 &&
        ((result.front() == '"' && result.back() == '"') ||
         (result.front() == '\'' && result.back() == '\''))) {
        result = result.substr(1, result.size() - 2);
    }
    return result;
}

int main() {
    BinarySearchTree courseTree;
    bool isLoaded = false;
    int choice = 0;
    string input;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        displayMenu();

        // End of input (for example, redirected input ran out): exit cleanly
        if (!readLine(input)) {
            cout << endl;
            break;
        }

        if (!parseMenuChoice(input, choice)) {
            string shown = trim(input);
            cout << (shown.empty() ? "(blank)" : shown) << " is not a valid option." << endl;
            choice = 0;                         // keep looping
            continue;
        }

        if (choice == 1) {
            // Option 1: ask for the file name and load it into the tree
            cout << "Enter the course data file name: ";
            string fileName;
            if (!readLine(fileName)) {
                cout << endl;
                break;
            }
            fileName = stripQuotes(fileName);

            if (fileName.empty()) {
                cout << "Error: no file name was entered." << endl;
            } else {
                bool loaded = loadCourses(fileName, courseTree);
                // A failed reload keeps whatever was loaded before
                isLoaded = loaded || !courseTree.IsEmpty();
            }
        } else if (choice == 2 || choice == 3) {
            // Options 2 and 3 need the data to be loaded first
            if (!isLoaded) {
                cout << "No course data is loaded. Please load the data file first (option 1)." << endl;
            } else if (choice == 2) {
                printCourseList(courseTree);
            } else {
                cout << "What course do you want to know about? ";
                string courseNumber;
                if (!readLine(courseNumber)) {
                    cout << endl;
                    break;
                }
                if (trim(courseNumber).empty()) {
                    cout << "Error: no course number was entered." << endl;
                } else {
                    searchCourse(courseTree, courseNumber);
                }
            }
        } else if (choice == 9) {
            cout << "Thank you for using the course planner!" << endl;
        } else {
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}
