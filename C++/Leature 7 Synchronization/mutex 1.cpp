#include <mutex>

using namespace std;

int main() {
    mutex m;        // No need for std:: prefix
    m.lock();       // acquire lock
    // Critical Section
    m.unlock();     // release lock
    return 0;
}

