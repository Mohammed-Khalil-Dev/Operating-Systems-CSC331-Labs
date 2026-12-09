#include <iostream>
#include <pthread.h>
using namespace std;

void* print_message(void*) {
  cout << "Threading\n";
  return NULL;
}
int main() {

  pthread_t t1;
  // Create thread
  //(pointer to thread, thread settings, function, function prams)  ?
  pthread_create(&t1, NULL, print_message, NULL);
  cout << "Hello ";

  // Wait for the thread to finish
  //(thread, return of function)  
  void* r;
  pthread_join(t1, &r);

  return 0;
}