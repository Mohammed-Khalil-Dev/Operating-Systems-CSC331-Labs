#include <iostream> 
#include<mutex>
#include <thread>  
using namespace std;


int counter=0;
mutex  m;
void f_thread(int x){
    m.lock();
    cout << "------Thread-"<< x <<" Start -----\n " ;
    cout<<" ->> Thread Counter - " << ++counter<<"\n";  
    // may not be needed to be srounded. we have to know what need to be protected
    cout<<"------Thread-"<< x <<" End ----- " <<"\n";
    m.unlock();
}

int main(){
    thread t1(f_thread,1);
    thread t2(f_thread,2);
    thread t3(f_thread,3);
    thread t4(f_thread,4);
    thread t5(f_thread,5);
    thread t6(f_thread,6);
    thread t7(f_thread,7);
    thread t8(f_thread,8);
    thread t9(f_thread,9);
    thread t10(f_thread,10);
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    t6.join();
    t7.join();
    t8.join();
    t9.join();
    t10.join();
    return EXIT_SUCCESS;
}
