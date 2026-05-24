/**
 * Module 06: Advanced C++ Object-Oriented Programming.
 * 
 * Demonstrates:
 * 1. Static attributes and static member methods.
 * 2. Method chaining using the 'this' pointer.
 * 3. The 'explicit' keyword preventing implicit conversions.
 * 4. Nested helper classes.
 * 5. C++ Smart Pointers (std::unique_ptr, std::shared_ptr, std::weak_ptr).
 * 6. Class templates integrated with OOP architecture.
 */

#include <iostream>
#include <string>
#include <memory>  // Required for C++ Smart Pointers
#include <vector>

// ===================================================
// 1. Static, Explicit, Nested & Chaining Example
// ===================================================

class DatabaseConnection {
public:
    // Nested Class (Helper structure contained within the parent scope)
    class ConnectionMetadata {
    public:
        std::string serverLocation;
        std::string driverVersion;
        
        ConnectionMetadata(std::string loc = "US-EAST", std::string ver = "v3.2")
            : serverLocation(loc), driverVersion(ver) {}
    };

private:
    // Instance-specific variables
    std::string host;
    int port;
    std::string databaseName;
    ConnectionMetadata metadata;

    // Static member variable (shared across ALL class instances)
    static int activeConnectionsCount;

public:
    // --- Constructor with 'explicit' keyword ---
    // Prevents dangerous implicit type conversions. For example, without 'explicit',
    // a line like: DatabaseConnection db = 8080; would compile and call this constructor!
    explicit DatabaseConnection(int connectionPort) 
        : host("localhost"), port(connectionPort), databaseName("prod_db") {
        activeConnectionsCount++;
        std::cout << "[DB Connection] Connection opened on port " << port << "." << std::endl;
        std::cout << " -> Total Active Connections: " << activeConnectionsCount << std::endl;
    }

    // --- Method Chaining with the 'this' pointer ---
    // By returning a reference to the current object (DatabaseConnection&),
    // we allow multiple configuration calls to be chained in a single line.
    DatabaseConnection& setHost(const std::string& dbHost) {
        this->host = dbHost; // Using 'this' to resolve naming conflicts
        return *this;        // Return the current object reference
    }

    DatabaseConnection& setDatabaseName(const std::string& dbName) {
        this->databaseName = dbName;
        return *this;
    }

    DatabaseConnection& setMetadata(const std::string& loc, const std::string& ver) {
        this->metadata.serverLocation = loc;
        this->metadata.driverVersion = ver;
        return *this;
    }

    void testQuery(const std::string& sql) const {
        std::cout << "[Query executed on " << host << ":" << port << "/" << databaseName 
                  << " (Region: " << metadata.serverLocation << ")]: " << sql << std::endl;
    }

    // --- Static Member Function ---
    // Operates on the class level. Can only access static variables. Has no 'this' pointer!
    static int getActiveConnectionsCount() {
        return activeConnectionsCount;
    }

    // Destructor updates statics
    ~DatabaseConnection() {
        activeConnectionsCount--;
        std::cout << "[DB Connection] Connection on port " << port << " closed." << std::endl;
        std::cout << " -> Remaining Active Connections: " << activeConnectionsCount << std::endl;
    }
};

// Initializing the static variable. Static members MUST be defined outside the class in C++.
int DatabaseConnection::activeConnectionsCount = 0;


// ===================================================
// 2. OOP + Templates (Generic Database Repositories)
// ===================================================

// Generic template structure represent a User entity
struct User {
    int id;
    std::string username;
};

// Generic template structure representing a Product entity
struct Product {
    int id;
    std::string name;
    double price;
};

// A generic template class simulating a database table/repository
template <typename T>
class Repository {
private:
    std::vector<T> storage;

public:
    void addRecord(const T& record) {
        storage.push_back(record);
        std::cout << "[Repository] Added record to repository." << std::endl;
    }

    const std::vector<T>& getAllRecords() const {
        return storage;
    }
};


// ===================================================
// 3. Smart Pointer Demonstration Functions
// ===================================================

void demonstrateUniquePtr() {
    std::cout << "\n--- A. std::unique_ptr (Exclusive Ownership) ---" << std::endl;
    {
        // std::unique_ptr holds exclusive ownership. Memory is freed automatically.
        std::unique_ptr<DatabaseConnection> conn1 = std::make_unique<DatabaseConnection>(3306);
        conn1->setHost("10.0.0.1").setDatabaseName("users_db");
        conn1->testQuery("SELECT * FROM users");

        // std::unique_ptr<DatabaseConnection> conn2 = conn1; // ERROR! Cannot copy a unique_ptr!
        
        // Ownership can be MOVED using std::move()
        std::unique_ptr<DatabaseConnection> conn2 = std::move(conn1);
        if (conn1 == nullptr) {
            std::cout << "conn1 is now null (ownership moved)." << std::endl;
        }
        conn2->testQuery("SELECT * FROM sessions");
        
        std::cout << "Exiting unique_ptr scope..." << std::endl;
    } // conn2 goes out of scope, DatabaseConnection is automatically deleted!
}

void demonstrateSharedAndWeakPtr() {
    std::cout << "\n--- B. std::shared_ptr & std::weak_ptr (Shared & Non-Owning) ---" << std::endl;
    
    // weak pointer declared outside to inspect from parent scope
    std::weak_ptr<DatabaseConnection> weakObserver;

    {
        // std::shared_ptr maintains a reference count of how many pointers share the resource.
        std::shared_ptr<DatabaseConnection> sharedConn1 = std::make_shared<DatabaseConnection>(5432);
        
        std::cout << "sharedConn1 Reference Count: " << sharedConn1.use_count() << std::endl;

        {
            // Copying is fully allowed and increments the reference count
            std::shared_ptr<DatabaseConnection> sharedConn2 = sharedConn1;
            std::cout << "sharedConn1 Reference Count (after copy): " << sharedConn1.use_count() << std::endl;
            
            // Assigning weak observer (Observer does NOT increment the ref count)
            weakObserver = sharedConn1;
            std::cout << "sharedConn1 Reference Count (with weak_ptr): " << sharedConn1.use_count() << std::endl;
            
            sharedConn2->testQuery("SELECT * FROM inventory");
            std::cout << "Exiting inner scope (sharedConn2 destroyed)..." << std::endl;
        } // sharedConn2 is destroyed, reference count decrements by 1

        std::cout << "sharedConn1 Reference Count (after inner scope): " << sharedConn1.use_count() << std::endl;
        
        // Checking if the observer's target is still active
        if (auto lockedConn = weakObserver.lock()) { // lock() safely upgrades weak_ptr to shared_ptr
            std::cout << "[Observer Check] Connection is still active!" << std::endl;
            lockedConn->testQuery("SELECT 1");
        }

        std::cout << "Exiting outer scope (sharedConn1 destroyed)..." << std::endl;
    } // sharedConn1 destroyed. Reference count hits 0. DatabaseConnection automatically deleted.

    // Checking the observer after memory has been freed
    std::cout << "\nChecking weak pointer after shared resources are deleted:" << std::endl;
    if (weakObserver.expired()) {
        std::cout << "[Observer Check] Connection has expired and was cleaned up!" << std::endl;
    }
}


int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   Module 06: Advanced C++ OOP Concepts" << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    // 1. Static and Method Chaining Demo
    std::cout << "--- 1. Static Members & Method Chaining ---" << std::endl;
    DatabaseConnection primaryDb(1433);
    
    // Method Chaining in action:
    primaryDb.setHost("db.company.com")
             .setDatabaseName("analytics")
             .setMetadata("EU-WEST", "v4.0");

    primaryDb.testQuery("SELECT COUNT(*) FROM telemetry");
    
    std::cout << "Current Global Connection Count (from static method): " 
              << DatabaseConnection::getActiveConnectionsCount() << std::endl << std::endl;


    // 2. Explicit Keyword Safety Demo
    std::cout << "--- 2. Explicit Constructor Prevention ---" << std::endl;
    // DatabaseConnection badImplicit = 9000; // ERROR! Compiling this fails because constructor is marked 'explicit'.
    DatabaseConnection correctExplicit(9000); // Allowed! Explicitly calling the constructor.
    std::cout << std::endl;


    // 3. Template and Generic Repository Demo
    std::cout << "--- 3. Class Templates in OOP ---" << std::endl;
    Repository<User> userRepo;
    userRepo.addRecord(User{1, "alice_dev"});
    userRepo.addRecord(User{2, "bob_admin"});

    Repository<Product> productRepo;
    productRepo.addRecord(Product{101, "RTX 5090", 1999.99});

    std::cout << "List of stored users:" << std::endl;
    for (const auto& u : userRepo.getAllRecords()) {
        std::cout << " - ID: " << u.id << ", User: " << u.username << std::endl;
    }
    std::cout << "List of stored products:" << std::endl;
    for (const auto& p : productRepo.getAllRecords()) {
        std::cout << " - ID: " << p.id << ", Product: " << p.name << ", Price: $" << p.price << std::endl;
    }


    // 4. Smart Pointer Demos
    demonstrateUniquePtr();
    demonstrateSharedAndWeakPtr();

    return 0;
}
