#include <thread>
#include <iostream>
#include <mutex>
#include <semaphore.h>

using namespace std;

const int FIRST_ODD_NUM = 1;
const int FIRST_EVEN_NUM = 2;
const int MAX = 100;

sem_t odd_sem;
sem_t even_sem;
mutex m;

void even() {
    for (int ev = FIRST_EVEN_NUM; ev < MAX; ev += 2) {
        //take a slot (even_sem--)
        sem_wait(&even_sem);  
        // this part is not needed because of sem
        //lock_guard auto locks the lock and auto unlock it at end of scope.
        //kinda like try(resourse) {}
        {
            lock_guard<mutex> lock(m);
            cout << " even " ;
        }
        //wakeup odd (odd_sem++)
        sem_post(&odd_sem);    
    }

}

void odd() {
    for (int od = FIRST_ODD_NUM; od < MAX; od += 2) {
        sem_wait(&odd_sem);    
        {
            lock_guard<mutex> lock(m);
            cout << " odd " ;
        }
        //wakeup even fun (even_sem++)
        sem_post(&even_sem);   
    }
}

int main() {
    // Initialize semaphores
    // since odd sem = 1 that means odd fun will alawys start first.
    // then it will switch bettween odd and even
    sem_init(&odd_sem, 0, 1);   
    //even starts waiting until it wokenup by odd function.
    sem_init(&even_sem, 0, 0);  
    
    thread E_thread(even);
    thread O_thread(odd);
    
    E_thread.join();
    O_thread.join();
    
    
    sem_destroy(&odd_sem);
    sem_destroy(&even_sem);
    
    return 0;
}