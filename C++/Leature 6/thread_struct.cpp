#include <iostream>
#include <thread>
using namespace std;
struct st {
    int r;
    int b;
} st1; // an object var
 
void print_message(st* x) {
    // -> get values from pointer?
    cout << "Threading: " << x->r + x->b << endl;
}
int main() {
    st1.r = 10;
    st1.b = 30;
    thread t1(print_message, &st1);
    cout << "Hello" << endl;
    
    t1.join();
    return 0;
}
 