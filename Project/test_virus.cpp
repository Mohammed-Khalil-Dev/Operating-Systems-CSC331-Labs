#include <iostream>
#include <vector>
#include <cstring>
#include <string>   
#include <cstdlib>  
#include <ctime>    
#include <unistd.h> 
using namespace std;

void slowlyFillMemory(int sizeOfBlockMB, double sleepDurationSeconds);
void spawnFakeUserTest(string binaryPath, bool isHog, string existingUser = "");
void cleanupFakeUsers();

int main(int argc, char* argv[]) {
    srand(time(nullptr)); // Seed random number generator
    string mode = (argc > 1) ? argv[1] : "";

    if (mode == "help" || mode == "--help" || mode == "-h") {
        cout << "Usage: sudo ./test_virus [mode] [options]\n"
             << "Modes:\n"
             << "  auto                 Create random tempuser_XXXX and run blacklisted virus_sim\n"
             << "  auto hog             Create random tempuser_XXXX and run memory-hog heavy_app\n"
             << "  auto hog <username>  Re-run memory hog as an existing tempuser to trigger Strike 2\n"
             << "  cleanup              Delete all tempuser_* accounts and /tmp test binaries\n"
             << "  idle                 Run simulated virus directly in current terminal\n"
             << "  hog                  Run memory allocator directly in current terminal\n";
        return 0;
    }
    // Auto-create a random fake user and launch the test in the background
    if (mode == "auto") {
        bool isHog = (argc > 2 && string(argv[2]) == "hog");
        string existingUser = (argc > 3) ? argv[3] : "";
        spawnFakeUserTest(argv[0], isHog, existingUser);
        return 0;
    }

    // Delete all temporary test users when finished
    if (mode == "cleanup") {
        cleanupFakeUsers();
        return 0;
    }

    cout << "[Test Program] Running PID: " << getpid() << endl;

    // Memory spike mode
    if (mode == "hog") {
        cout << "[Test Program] Allocating memory..." << endl;
        slowlyFillMemory(25, 1);
    }

    // Default: simulate a blacklisted program idling in the background
    if (mode == "idle" || mode == "") {
        cout << "[Test Program] Simulating blacklisted process..." << endl;
        while (true) {
            sleep(1);
        }
    }

    return 0;
}

void slowlyFillMemory(int sizeOfBlockMB, double sleepDurationSeconds) {
        vector<char*> memoryChunks;
        int sizeOfBlockBytes = sizeOfBlockMB * 1024 * 1024; // sizeOfBlockMB in bytes
        int totalAllocatedMB = 0;
        // Ask Linux for total physical RAM in MB (total pages * page size)
        double totalRamMB = (double)sysconf(_SC_PHYS_PAGES) * sysconf(_SC_PAGE_SIZE) / (1024 * 1024);
        while (true) {
            // Allocate sizeOfBlockMB at a time and fill it so the OS counts it in %MEM
            char* block = new char[sizeOfBlockBytes];
            //fill block with 1s to ensure the memory is actually used
            memset(block, 1, sizeOfBlockBytes);
            memoryChunks.push_back(block);
            
            totalAllocatedMB += sizeOfBlockMB;
            double percentUsed = (totalAllocatedMB / totalRamMB) * 100.0;
            cout << "[Test Program] Memory Used: " << totalAllocatedMB << " MB / "
             << (int)totalRamMB << " MB (" << percentUsed << "%)" << endl;
            
            sleep(sleepDurationSeconds);
        }
}

void spawnFakeUserTest(string executablePath, bool isHog, string existingUser) {
    // Copy executable to /tmp so other users have permission to run it
    string targetPath = isHog ? "/tmp/heavy_app" : "/tmp/virus_sim";
    string copyCommand = "cp " + executablePath + " " + targetPath;
    string makeTargetExecutable = "chmod +x " + targetPath;
    system(copyCommand.c_str());
    system(makeTargetExecutable.c_str());

    // Create a new random user unless an existing username was provided
    string fakeUser = existingUser;
    if (fakeUser == "") {
        int randomNum = 1000 + (rand() % 9000);
        fakeUser = "tempuser_" + to_string(randomNum);
        string addFakeUser = "useradd -m " + fakeUser;
        system(addFakeUser.c_str());
        cout << "[Spawner] Created fake user: " << fakeUser << endl;
    } 
    else {
        cout << "[Spawner] Reusing fake user: " << fakeUser << endl;
    }

    // Launch the program as the fake user in the background (&)
    string runExecutableFromFakeUser = "sudo -u " + fakeUser + " " + targetPath;
    if (isHog) {
        runExecutableFromFakeUser += " hog";
    }
    else {
        runExecutableFromFakeUser += " idle";
    }
    runExecutableFromFakeUser += " &"; // Run in the background
    system(runExecutableFromFakeUser.c_str());

    cout << "[Spawner] Launched " << targetPath << " as " << fakeUser << endl;
    if (isHog) {
        cout << "[Tip] To trigger other Strikes on this SAME user later, run:\n"
             << "      sudo ./test_virus auto hog " << fakeUser << endl;
    }
}

void cleanupFakeUsers() {
    cout << "[Cleanup] Removing all tempuser_* accounts and /tmp test files..." << endl;

    // Find every folder in /home starting with "tempuser_", stop any running processes, and delete the user
    system("for u in $(ls /home | grep '^tempuser_'); do pkill -u $u 2>/dev/null; userdel -r $u 2>/dev/null; done");

    // Delete the copied test programs in /tmp
    system("rm -f /tmp/virus_sim /tmp/heavy_app");

    cout << "[Cleanup] Done." << endl;
}