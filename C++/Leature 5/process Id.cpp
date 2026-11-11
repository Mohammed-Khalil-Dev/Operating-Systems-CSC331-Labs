#include <iostream>
#include <unistd.h>
using namespace std;
 
void funct1();
void funct2();
// all same since single thread program
int main() {
    cout << "\nThe Main Program: " << getpid() << endl;
    funct1();
    funct2();
    cout << "\nThe Main Program: " << getpid() << endl;
    return EXIT_SUCCESS;
}
 
void funct1() {
    cout << "\n--------------------------------------";
    cout << "\nThe funct1() Process ID: " << getpid() << endl;
}
 
void funct2() {
    cout << "\n--------------------------------------";
    cout << "\nThe funct2() Process ID: " << getpid() << endl;
}