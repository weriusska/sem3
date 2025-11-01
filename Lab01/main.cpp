#include <iostream>   
#include "test.h" 


int main() {
    
    testBasicOperationsAll();
    testCopyOperationsAll();
    testMoveOperationsAll();
    testEqualityAll();
    testExceptions();

    std::cout << "All tests finished." << std::endl;
    return 0;
}