#include <iostream>
#include <thread>
using namespace std;
 
void threadFunc() {
    cout << "*******" << endl;
    cout << "I am thread" << endl;
    cout << "*******" << endl;
}
 
int main() {
    cout << "Main Program" << endl;
    
    thread FuncTest1(threadFunc);
    FuncTest1.join(); // Main thread waits for FuncTest1 thread to finish
    
    cout << "End of Main Program" << endl;
    return 0;
}