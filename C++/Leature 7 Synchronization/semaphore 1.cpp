#include <semaphore.h>
int main()	{
    sem_t	sem;
    // sem init_value = number of threads that can enter at same time(1 acts like mutex lock)
    //pram 1: take address so all threads modify same one
    //pram 2: shared 0 shared bettween threads not process
    //pram 3: sem init value.
    sem_init(&sem,	0,	1);
    // 1. sem-- (try to take a slot)
    // 2. If sem < 0, sleep in wait list; otherwise enter CS
    sem_wait(&sem); 
    //Critical Section
    sem_post(&sem); // sem++ (free up a slot + wake up next thread in wait list if any)
}
