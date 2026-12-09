#include <iostream>
#include <thread>  
using namespace std;

void threadFunc(int p1) {
    
  cout << "Welcome to Multithreading: " << p1 << endl;
}
int main() {
  // Direct function call
  threadFunc(1);

  // [Class]  [Object Name] ( [Constructor Argument] )
  // thread [threadname]([function to run as thread], pram1, pram2...)
  //thread is more morden the pthread
  thread FuncTest1(threadFunc, 1);
  // wait for thread to finish
  // show error if main finished first
  FuncTest1.join();
  return EXIT_SUCCESS;

}