#include <iostream>
#include <string>
#include <stdexcept>
#include <type_traits> 

#include "test.h"      
#include "kolejka.h"   


template<typename T>
void testBasicOperations(const std::string& typeName) {
    std::cout << "--- Testing " << typeName << " queue ---" << std::endl;
    Queue<T> q;

    T lval; // Zmienna do testowania l-value

    if constexpr (std::is_same_v<T, int>) {
        lval = 20;
        std::cout << "Adding 10 (r-value)..." << std::endl;
        q.add(10); // r-value
        std::cout << "Adding " << lval << " (l-value)..." << std::endl;
        q.add(lval);
        q.add(30); // r-value
    }
    else if constexpr (std::is_same_v<T, double>) {
        lval = 9.81;
        std::cout << "Adding 3.14159 (r-value)..." << std::endl;
        q.add(3.14159); // r-value
        std::cout << "Adding " << lval << " (l-value)..." << std::endl;
        q.add(lval);
        q.add(2.718); // r-value
    }
    else if constexpr (std::is_same_v<T, std::string>) {
        lval = "Hello";
        std::cout << "Adding \"World\" (r-value)..." << std::endl;
        q.add("World"); // r-value
        std::cout << "Adding \"" << lval << "\" (l-value)..." << std::endl;
        q.add(lval);
        q.add("Test"); // r-value
    }

    q.print();
    std::cout << "First element: " << q.first() << std::endl;

    std::cout << "Removing one element..." << std::endl;
    q.pop();
    q.print();
    std::cout << "New first element: " << q.first() << std::endl;
}

template<typename T>
void testCopyOperations(const std::string& typeName) {
    std::cout << "--- Testing " << typeName << " copy operations ---" << std::endl;

    Queue<T> q1;

    if constexpr (std::is_same_v<T, int>) {
        q1.add(1); 
        q1.add(2); 
        q1.add(3);
    }
    else if constexpr (std::is_same_v<T, double>) {
        q1.add(1.1); 
        q1.add(2.2); 
        q1.add(3.3);
    }
    else if constexpr (std::is_same_v<T, std::string>) {
        q1.add("One"); 
        q1.add("Two"); 
        q1.add("Three");
    }

    std::cout << "Original queue:" << std::endl;
    q1.print();

    std::cout << "Testing copy constructor (Queue q2 = q1)..." << std::endl;
    Queue<T> q2 = q1;
    std::cout << "Copied queue:" << std::endl;
    q2.print();

    std::cout << "Testing deep copy (removing from original)..." << std::endl;
    q1.pop();
    std::cout << "Original after removal:" << std::endl;
    q1.print();
    std::cout << "Copy should remain unchanged:" << std::endl;
    q2.print();
}

template<typename T>
void testEquality(const std::string& typeName) {
    std::cout << "--- Testing " << typeName << " equality ---" << std::endl;

    Queue<T> q1, q2, q3;

    
    if constexpr (std::is_same_v<T, int>) {
        q1.add(10); q1.add(20);
        q2.add(10); q2.add(20);
        q3.add(10); q3.add(99);
    }
    else if constexpr (std::is_same_v<T, double>) {
        q1.add(3.14); q1.add(1.618);
        q2.add(3.14); q2.add(1.618);
        q3.add(3.14); q3.add(2.718);
    }
    else if constexpr (std::is_same_v<T, std::string>) {
        q1.add("Ala"); q1.add("ma");
        q2.add("Ala"); q2.add("ma");
        q3.add("Ala"); q3.add("kota");
    }

    std::cout << "q1 == q2 (identical): " << (q1 == q2) << std::endl;
    std::cout << "q1 == q3 (different): " << (q1 == q3) << std::endl;
    std::cout << "q1 != q3 (different): " << (q1 != q3) << std::endl;
}

template<typename T>
void testMoveOperations(const std::string& typeName) {
    std::cout << "--- Testing " << typeName << " move operations ---" << std::endl;

    Queue<T> q1;

    if constexpr (std::is_same_v<T, int>) {
        q1.add(100); q1.add(200); q1.add(300);
    }
    else if constexpr (std::is_same_v<T, double>) {
        q1.add(1.5); q1.add(2.5); q1.add(3.5);
    }
    else if constexpr (std::is_same_v<T, std::string>) {
        q1.add("First"); q1.add("Second"); q1.add("Third");
    }

    std::cout << "Original queue (q1):" << std::endl;
    q1.print();

    std::cout << "Testing move constructor (Queue q2 = std::move(q1))..." << std::endl;
    Queue<T> q2 = std::move(q1);
    std::cout << "Destination (q2) after move:" << std::endl;
    q2.print();
    std::cout << "Source (q1) after move (should be empty):" << std::endl;
    q1.print();

    std::cout << "Testing move assignment (q3 = std::move(q2))..." << std::endl;
    Queue<T> q3;

 
    if constexpr (std::is_same_v<T, int>) {
        q3.add(999);
    }
    else if constexpr (std::is_same_v<T, double>) {
        q3.add(99.9);
    }
    else if constexpr (std::is_same_v<T, std::string>) {
        q3.add("Old");
    }

    std::cout << "q3 before move assignment:" << std::endl;
    q3.print();
    q3 = std::move(q2);
    std::cout << "Destination (q3) after move assignment:" << std::endl;
    q3.print();
    std::cout << "Source (q2) after move assignment (should be empty):" << std::endl;
    q2.print();
}


void testBasicOperationsAll() {
    std::cout << "=== Testing Basic Queue Operations ===" << std::endl;
    testBasicOperations<int>("int");
    std::cout << std::endl;
    testBasicOperations<double>("double");
    std::cout << std::endl;
    testBasicOperations<std::string>("string");
    std::cout << "======================================" << std::endl << std::endl;
}

void testCopyOperationsAll() {
    std::cout << "=== Testing Copy Operations ===" << std::endl;
    testCopyOperations<int>("int");
    std::cout << std::endl;
    testCopyOperations<double>("double");
    std::cout << std::endl;
    testCopyOperations<std::string>("string");
    std::cout << "======================================" << std::endl << std::endl;
}

void testMoveOperationsAll() {
    std::cout << "=== Testing Move Operations ===" << std::endl;
    testMoveOperations<int>("int");
    std::cout << std::endl;
    testMoveOperations<double>("double");
    std::cout << std::endl;
    testMoveOperations<std::string>("string");
    std::cout << "======================================" << std::endl << std::endl;
}

void testEqualityAll() {
    std::cout << "=== Testing Equality Operations ===" << std::endl;
    std::cout << std::boolalpha; 
    testEquality<int>("int");
    std::cout << std::endl;
    testEquality<double>("double");
    std::cout << std::endl;
    testEquality<std::string>("string");
    std::cout << "======================================" << std::endl << std::endl;
}

void testExceptions() {
    std::cout << "=== Testing Exceptions ===" << std::endl;
    Queue<std::string> q; 

    std::cout << "Removing from empty queue..." << std::endl;
    try {
        q.pop();
    }
    catch (const std::underflow_error& e) {
        std::cout << "Caught exception (GOOD): " << e.what() << std::endl;
    }

    std::cout << "Getting first element from empty queue..." << std::endl;
    try {
        q.first();
    }
    catch (const std::underflow_error& e) {
        std::cout << "Caught exception (GOOD): " << e.what() << std::endl;
    }
    std::cout << "==========================" << std::endl;
}