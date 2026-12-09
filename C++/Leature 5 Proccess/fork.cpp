#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <iostream>
using namespace std;
 

int main()
{
    cout << "Main Program PID: " << getpid() << endl;
 
    pid_t pid = fork();
    if(pid < 0) {
        cerr << "ERROR: fork() failed!" << endl;
        return EXIT_FAILURE;
    }
    else if (pid == 0) {  // Child process
        cout << "\n--- Child Process ---" << endl;
        cout << "Child PID: " << getpid() << endl;
        cout << "Parent PID: " << getppid() << endl;
        cout << "--- End Child ---" << endl;
    }
    else {  // Parent process
        cout << "\n--- Parent Process ---" << endl;
        cout << "Parent PID: " << getpid() << endl;
        cout << "Child PID: " << pid << endl;
        
        int status;
        wait(&status); // pass by refernce. wait for child to finish
        cout << "Child process finished" << endl;
        cout << "--- End Parent ---" << endl;
    }
 
    cout << "Process " << getpid() << " ending" << endl;
    return EXIT_SUCCESS;
}