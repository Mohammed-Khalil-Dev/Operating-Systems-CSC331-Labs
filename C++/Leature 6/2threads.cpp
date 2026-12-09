#include <thread>
#include <iostream>
using namespace std;

// Functions to be executed as separate threads

void even() {
  for (int i = 0; i <= 25; i += 2)
    cout << i << " ";
  cout << endl;
}

void odd() {
  for (int i = 1; i <= 25; i += 2)
    cout << i << " ";
  cout << endl;

}
int main() {

  // Create new thread objects and assign tasks to them.
  thread t1(even);
  thread t2(odd);
  // Make the main thread wait for both threads to finish
  //order dont matter
  t1.join();
  t2.join();



  return 0;

}