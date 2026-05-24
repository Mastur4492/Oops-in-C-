/**
 * Module 01: Classes and Objects
 * 
 * Demonstrates:
 * 1. Defining a class with public and private sections.
 * 2. Defining member functions inside and outside the class definition.
 * 3. Stack vs Heap allocation of objects.
 * 4. Accessing members using dot (.) and arrow (->) operators.
 */

#include <iostream>
#include <string>

// A simple C++ struct. In C++, structs default to public access.
struct SimplePoint {
    int x; // public by default
    int y; // public by default
};

// Defining a Class. In C++, classes default to private access.
class Student {
private:
    // Attributes (data members) - Hidden from the outside world (Encapsulation)
    std::string name;
    int rollNumber;
    double grade;

public:
    // Getter/Setter methods to safely interact with private members
    void setDetails(std::string studentName, int studentRoll, double studentGrade) {
        name = studentName;
        rollNumber = studentRoll;
        grade = studentGrade;
    }

    // Member function defined INSIDE the class (implicitly inline)
    void printDetails() {
        std::cout << "--- Student Profile ---" << std::endl;
        std::cout << "Name        : " << name << std::endl;
        std::cout << "Roll Number : " << rollNumber << std::endl;
        std::cout << "Grade (GPA) : " << grade << std::endl;
        std::cout << "-----------------------" << std::endl;
    }

    // Member function DECLARATION. Implementation is defined outside the class.
    void study(std::string subject);
};

// Member function IMPLEMENTATION outside the class.
// We use the Scope Resolution Operator (::) to tell the compiler this function belongs to the Student class.
void Student::study(std::string subject) {
    std::cout << name << " is currently studying " << subject << "!" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   Module 01: Classes and Objects       " << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    // --- 1. Demonstration of Struct default visibility ---
    std::cout << "[Step 1] Struct Default Access (Public by default):" << std::endl;
    SimplePoint pt;
    pt.x = 10; // Allowed! x is public by default in structs
    pt.y = 20;
    std::cout << "Point coordinates: (" << pt.x << ", " << pt.y << ")" << std::endl << std::endl;

    // --- 2. Stack Allocation of Objects ---
    std::cout << "[Step 2] Instantiating Student on the Stack (Automatic Memory):" << std::endl;
    Student stackStudent;
    
    // stackStudent.name = "Alice"; // ERROR! 'name' is private and cannot be accessed directly.
    stackStudent.setDetails("Alice Smith", 101, 3.9);
    stackStudent.printDetails();
    stackStudent.study("Computer Science");
    std::cout << std::endl;

    // --- 3. Heap Allocation of Objects ---
    std::cout << "[Step 3] Instantiating Student on the Heap (Dynamic Memory):" << std::endl;
    // We use the 'new' keyword, which returns a pointer to the allocated memory on the heap.
    Student* heapStudent = new Student();

    // Use the Arrow Operator (->) to access member functions/variables of an object pointer.
    heapStudent->setDetails("Bob Jones", 102, 3.7);
    heapStudent->printDetails();
    heapStudent->study("Mathematics");

    // CRITICAL: Since heapStudent was allocated on the Heap with 'new',
    // we MUST release its memory manually using 'delete' to prevent memory leaks.
    std::cout << "\n[Step 4] Releasing Heap Student memory manually..." << std::endl;
    delete heapStudent;
    heapStudent = nullptr; // Good practice: prevent wild pointer

    std::cout << "\nProgram executed successfully!" << std::endl;
    return 0;
}
