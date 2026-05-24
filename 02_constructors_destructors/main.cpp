/**
 * Module 02: Constructors, Destructors, and Resource Management
 * 
 * Demonstrates:
 * 1. Default, Parameterized, and Delegating Constructors.
 * 2. Member Initialization Lists.
 * 3. Deep Copying (Copy Constructor & Copy Assignment Operator).
 * 4. Move Semantics (C++11 Move Constructor & Move Assignment Operator).
 * 5. Destructor resource cleanup.
 */

#include <iostream>
#include <utility> // For std::move

class DynamicArray {
private:
    int* data;    // Pointer to heap-allocated array
    size_t size;  // Size of the array

public:
    // --- 1. Default Constructor ---
    DynamicArray() : data(nullptr), size(0) {
        std::cout << "[Constructor] Default Constructor called. (Size = 0)" << std::endl;
    }

    // --- 2. Parameterized Constructor ---
    // Uses member initialization list to initialize size and allocate memory on heap
    DynamicArray(size_t n, int defaultValue = 0) : size(n) {
        std::cout << "[Constructor] Parameterized Constructor called. (Size = " << size << ")" << std::endl;
        data = new int[size];
        for (size_t i = 0; i < size; ++i) {
            data[i] = defaultValue;
        }
    }

    // --- 3. Delegating Constructor ---
    // Delegates the initialization of an array of size 5 with default value 99
    DynamicArray(int defaultValue) : DynamicArray(5, defaultValue) {
        std::cout << "[Constructor] Delegating Constructor finished delegation." << std::endl;
    }

    // --- 4. Copy Constructor (Deep Copy) ---
    // Crucial for managing heap resources! Allocates fresh memory instead of copying pointer.
    DynamicArray(const DynamicArray& other) : size(other.size) {
        std::cout << "[Copy Constructor] Deep Copying " << other.size << " elements..." << std::endl;
        if (other.data != nullptr) {
            data = new int[size];
            for (size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }
    }

    // --- 5. Copy Assignment Operator (Deep Copy) ---
    // Used when assigning an existing object to another existing object (e.g. arr1 = arr2)
    DynamicArray& operator=(const DynamicArray& other) {
        std::cout << "[Copy Assignment] Deep Copy assigning..." << std::endl;
        
        // 1. Self-assignment check (e.g., arr = arr;)
        if (this == &other) {
            return *this;
        }

        // 2. Release existing heap resources to avoid memory leaks!
        delete[] data;

        // 3. Copy state
        size = other.size;
        if (other.data != nullptr) {
            data = new int[size];
            for (size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }

        return *this; // Return *this to allow method chaining (e.g., a = b = c;)
    }

    // --- 6. Move Constructor (C++11 Move Semantics) ---
    // Efficiently steals resources from a temporary/rvalue object (other)
    // Marks other's pointers to nullptr so it doesn't delete the resources we just stole!
    DynamicArray(DynamicArray&& other) noexcept : data(other.data), size(other.size) {
        std::cout << "[Move Constructor] Stealing resources of size " << other.size << "..." << std::endl;
        
        // Nullify source object to prevent its destructor from freeing our stolen memory!
        other.data = nullptr;
        other.size = 0;
    }

    // --- 7. Move Assignment Operator (C++11 Move Semantics) ---
    DynamicArray& operator=(DynamicArray&& other) noexcept {
        std::cout << "[Move Assignment] Stealing resources..." << std::endl;
        
        // Self-assignment check
        if (this == &other) {
            return *this;
        }

        // Clean up our current resources
        delete[] data;

        // Transfer ownership
        data = other.data;
        size = other.size;

        // Reset source object
        other.data = nullptr;
        other.size = 0;

        return *this;
    }

    // --- 8. Destructor ---
    // Destroys heap memory, preventing memory leaks when objects go out of scope.
    ~DynamicArray() {
        if (data != nullptr) {
            std::cout << "[Destructor] Deallocated dynamic array of size " << size << "." << std::endl;
            delete[] data;
            data = nullptr;
        } else {
            std::cout << "[Destructor] Destructor called for empty array." << std::endl;
        }
    }

    // Helper methods
    void set(size_t index, int value) {
        if (index < size) data[index] = value;
    }

    void print() const {
        std::cout << "Array Contents: [";
        for (size_t i = 0; i < size; ++i) {
            std::cout << data[i] << (i + 1 < size ? ", " : "");
        }
        std::cout << "] (Size: " << size << ")" << std::endl;
    }
};

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   Module 02: Constructors & Destructors" << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    // 1. Lifecycle: Constructors & Delegating
    std::cout << "--- 1. Creating objects via Constructors ---" << std::endl;
    {
        DynamicArray arr1;          // Default Constructor
        DynamicArray arr2(4, 10);    // Parameterized Constructor
        DynamicArray arr3(5);        // Delegating Constructor (size 5, defaults to 99)
        
        arr2.print();
        arr3.print();
        std::cout << "Closing scope: arr1, arr2, arr3 should be destroyed automatically." << std::endl;
    } // Here, destructors for arr3, arr2, arr1 fire in reverse order of creation!
    std::cout << "Scope closed." << std::endl << std::endl;

    // 2. Demonstration of Deep Copy
    std::cout << "--- 2. Deep Copy Demonstration ---" << std::endl;
    DynamicArray original(3, 7);
    original.print();

    std::cout << "\nCreating a copy via Copy Constructor:" << std::endl;
    DynamicArray copy(original); // Copy constructor called
    copy.set(0, 99); // Modify the copy only
    
    std::cout << "After modifying the copy:" << std::endl;
    original.print(); // original remains [7, 7, 7] (Unchanged!)
    copy.print();     // copy is now [99, 7, 7]
    std::cout << "Deep copy succeeded! Both arrays have independent heap memories." << std::endl << std::endl;

    std::cout << "Copy Assignment Demonstration:" << std::endl;
    DynamicArray assigned;
    assigned = original; // Copy Assignment called
    assigned.print();
    std::cout << std::endl;

    // 3. Demonstration of Move Semantics (C++11)
    std::cout << "--- 3. Move Semantics (C++11) Demonstration ---" << std::endl;
    
    // We use std::move() to convert 'original' (lvalue) to an rvalue,
    // which triggers the Move Constructor instead of copying!
    std::cout << "\nMoving 'original' into 'movedTo':" << std::endl;
    DynamicArray movedTo(std::move(original)); 

    std::cout << "\nAfter Moving:" << std::endl;
    std::cout << "movedTo array: ";
    movedTo.print(); // Contains [7, 7, 7] originally owned by 'original'
    
    std::cout << "original array: ";
    original.print(); // Safely reset to size 0 and nullptr! No double free crash.
    std::cout << std::endl;

    std::cout << "Program exiting. Destructors will trigger for active objects." << std::endl;
    return 0;
}
