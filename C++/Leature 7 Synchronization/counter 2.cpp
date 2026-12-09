#include <iostream>
#include <thread>
#include <mutex>
using namespace std;
// #define: Find-and-replace constant before compiling (no = or ;)) or use constent
#define NUM_THREAD 5000 
const int EXPECTED_COUNTER_VALUE = -2500;
int counter=0;
mutex m;
void inc_fun(int x){ 
    m.lock(); 
    counter = counter + x;
    m.unlock();

 }//end inc
void dec_fun(int x){ 
    m.lock();
    counter = counter - x;
    m.unlock();
}//end dec
int main() {

    thread t[NUM_THREAD]; // array of threads
    for (int i=0; i< NUM_THREAD;i++) {
        
        if(i%2 == 0) {
            t[i] = thread(inc_fun,i);
        }
        else {
            t[i] = thread(dec_fun,i);
        }
           
    }//end for
    for (int i=0; i < NUM_THREAD;i++) {
        t[i].join();
    }
    cout<<"\n Thread Counter : " << counter <<endl;
    cout<< "expected total? " << (counter == EXPECTED_COUNTER_VALUE) << endl;
    return EXIT_SUCCESS;

}