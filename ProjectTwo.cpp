//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Kayla Milberger
// Version     : 1.0
// Description : ABCU Advising Assistance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

//-------------------------------------------------------------
// Structure representing a course
//-------------------------------------------------------------
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

//-------------------------------------------------------------
// Node structure for the Binary Search Tree
//-------------------------------------------------------------
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course aCourse) {
        course = aCourse;
        left = right = nullptr;
    }
};

//-------------------------------------------------------------
// Binary Search Tree class
//-------------------------------------------------------------
class BinarySearchTree {
private:
    Node* root;

    // Recursive helper for inserting a node
    void addNode(Node* node, Course course) {
        if (course.courseNumber < node->course.courseNumber) {
            if (node->left == nullptr)
                node->left = new Node(course);
            else
                addNode(node->left, course);
        }
        else {
            if (node->right == nullptr)
                node->right = new Node(course);
            else
                addNode(node->right, course);
        }
    }

    // Recursive helper for printing in-order traversal
    void inOrder(Node* node) {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
        inOrder(node->right);
    }

    // Recursive helper for searching by course number
    Course search(Node* node, string courseNumber) {
        if (node == nullptr) return Course();
        if (node->course.courseNumber == courseNumber)
            return node->course;
        if (courseNumber < node->course.courseNumber)
            return search(node->left, courseNumber);
        else
            return search(node->right, courseNumber);
    }

public:
    BinarySearchTree() { root = nullptr; }

    // Insert a new course
    void Insert(Course course) {
        if (root == nullptr)
            root = new Node(course);
        else
            addNode(root, course);
    }

    // Print all courses in alphanumeric order
    void PrintInOrder() { inOrder(root); }

    // Search for a specific course
    Course Search(string courseNumber) { return search(root, courseNumber); }
};

//-------------------------------------------------------------
// Function to split a string by commas
//-------------------------------------------------------------
vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    string token;
    stringstream ss(str);
    while (getline(ss, token, delimiter)) {
        if (!token.empty()) tokens.push_back(token);
    }
    return tokens;
}

//-------------------------------------------------------------
// Function to load courses from a CSV file
//-------------------------------------------------------------
void loadCourses(const string& filename, BinarySearchTree& bst) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open file " << filename << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        vector<string> tokens = split(line, ',');
        if (tokens.size() < 2) continue;  // skip bad lines

        Course course;
        course.courseNumber = tokens[0];
        course.courseTitle = tokens[1];

        for (size_t i = 2; i < tokens.size(); ++i)
            course.prerequisites.push_back(tokens[i]);

        bst.Insert(course);
    }
    file.close();
    cout << "Courses successfully loaded from " << filename << endl;
}

//-------------------------------------------------------------
// Function to display one course with prerequisites
//-------------------------------------------------------------
void printCourse(Course course) {
    if (course.courseNumber.empty()) {
        cout << "Course not found.\n";
        return;
    }
    cout << course.courseNumber << ", " << course.courseTitle << endl;
    cout << "Prerequisites: ";
    if (course.prerequisites.empty()) cout << "None";
    else {
        for (size_t i = 0; i < course.prerequisites.size(); ++i) {
            cout << course.prerequisites[i];
            if (i < course.prerequisites.size() - 1) cout << ", ";
        }
    }
    cout << endl;
}

//-------------------------------------------------------------
// Main program
//-------------------------------------------------------------
int main() {
    BinarySearchTree bst;
    string filename;
    int choice = 0;

    while (choice != 9) {
        cout << "\nMenu:\n";
        cout << "  1. Load Data Structure\n";
        cout << "  2. Print Course List\n";
        cout << "  3. Print Course\n";
        cout << "  9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // clear leftover newline

        switch (choice) {
        case 1:
            cout << "Enter the file name (e.g., CS 300 ABCU_Advising_Program_Input.csv): ";
            getline(cin, filename);
            loadCourses(filename, bst);
            break;

        case 2:
            cout << "\nCourse List:\n";
            bst.PrintInOrder();
            break;

        case 3: {
            cout << "Enter course number (e.g., CSCI101): ";
            string courseNumber;
            getline(cin, courseNumber);
            Course course = bst.Search(courseNumber);
            printCourse(course);
            break;
        }

        case 9:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Please enter a valid option.\n";
        }
    }
    return 0;
}
