#include<thread>
#include<iostream>
#include <mutex>
using namespace std;

mutex m;
int FIRST_ODD_NUM=1;  
int FIRST_EVEN_NUM=2;  
int MAX=100;
//they share the same lock object
//so if one lock other can not enter
//for example even locks so odd fun have to wait.
//it may be even or odd first
void even() {
    m.lock();
    int Ev;
    for(Ev = FIRST_EVEN_NUM; Ev < MAX; Ev+=2)
    cout<<" even " <<Ev;
    m.unlock();
}
void odd() {
    m.lock();
    int od;
    for(od = FIRST_ODD_NUM; od < MAX; od+=2)
    cout<<" odd "<<od;
    m.unlock();
}

int main() {
    thread E_thread(even);  
    thread O_thread(odd);  
    E_thread.join(); 
    O_thread.join();  
    cout << endl;
    return EXIT_SUCCESS;
}
