#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <iostream>
using namespace std;
 
 
int main()
{
    cout << "\nMain Program Starting - PID: " << getpid() << endl;
    
    pid_t pid = fork();
    
    if (pid < 0) {
        cerr << "\nError: Process failed to create" << endl;
        return EXIT_FAILURE;
    }
    else if (pid == 0) { // child process
        cout << "\n[CHILD] Process created - PID: " << getpid() << endl;
        for (int i = 0; i <= 10; i++) {
            cout << "[CHILD] Iteration " << i << " - PID: " << getpid() << endl;
        }
        cout << "[CHILD] Finished" << endl;
    }
    else { // parent process
        // wait for child. if remove parent may finish first
        wait(NULL);
        cout << "\n[PARENT] Created child with PID: " << pid << endl;

        for (int j = 0; j <= 10; j++) {
            cout << "[PARENT] Iteration " << j << " - PID: " << getpid() << endl;
        }
        
        cout << "[PARENT] Finished" << endl;
    }
    
    cout << "\nProcess " << getpid() << " ending" << endl;
    return EXIT_SUCCESS;
}