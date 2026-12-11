// #include: pastes the actual library file from the system into this file
#include <iostream>
#include <pthread.h>
// namespace: logical package/group label inside C++ libraries (unpacks std::)
using namespace std;

//void: nothing
//void*: any address
void* print_message(void* arg) {
  // *: with types (infront x*) address of type x
  // Step 1: Relabel the mystery address as a string address (looks similar to casting)
  string* ptr = (string*)arg;  
  // *: with pointers (at back *pr) what inside the address
  // Step 2: Follow that address to pull out "Hello"
  string s1 = *ptr;            
  cout << "threading in print_message " << s1 << endl;
  // put the result in heap since local vars will be gone from stack
  string* result = new string(*ptr + " from thread");
  return result;
}
int main() {

  pthread_t t1;
  string s1 = "return value";
  // Create thread
  //(pointer to thread, thread settings, function,
  //prams as address)
  // & turn a var into an address
  // function == &function
  pthread_create(&t1, NULL, print_message, &s1);
  //std: Standard library
  // :: looks inside namespace and static class . looks inside an object
  std::cout << "Hi ";   

  // Wait for the thread to finish
  //(thread, return of function)  
  //void*: any address
  void* r;
  pthread_join(t1, &r);
  string* return_pointer = (string*)r;
  string return_value = *return_pointer;
  cout << "value from function: " << return_value << endl;

  return EXIT_SUCCESS;
}