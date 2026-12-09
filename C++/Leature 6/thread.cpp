#include <iostream>
#include <thread>  
using namespace std;

void threadFunc() {
    
  cout << "Welcome to Multithreading" << endl;
}
int main() {
  // Direct function call
  threadFunc();
  
  // thread [threadname]([function to run as thread], pram?)
  // no prams alowed?
  thread FuncTest1(threadFunc);
  // wait for thread to finish
  // show error if main finished first
  FuncTest1.join();
  return EXIT_SUCCESS;

}