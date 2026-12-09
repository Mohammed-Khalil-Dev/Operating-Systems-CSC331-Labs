#include <unistd.h>    // for getpid, fork,
#include <sys/types.h>  // for pid_t type
#include <sys/wait.h>   // for wait()
#include <stdlib.h>    // for exit()
#include <iostream>    // for cin, cout
using namespace std;
 
pid_t pid;  // global variable
 
int main()
{
    cout << "Main Program:" << getpid() << endl;
 
    int status;
    pid = fork();
 
    if(pid < 0)
        cout << "\nERROR: fork() failed!" << endl;
 
    else if (pid == 0) {  // child process
        cout << "\nChild Process ID:" << getpid() << endl;
        execlp("/bin/ls", "ls", NULL);
    }
    else {  // parent process
        cout << "\nParent Process ID:" << getpid() << endl;
        wait(&status);  // parent waits for the child to finish
        cout << "Child exit code:" << WEXITSTATUS(status) << endl;
    }
 
    cout << "\nEnd of Main Program:" << getpid() << endl;
    return 0;
}