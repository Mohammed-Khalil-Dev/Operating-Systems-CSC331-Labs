#include <iostream>
#include <fstream>   
#include <string>
#include <cstdlib>   
using namespace std;

const double MAX_MEMORY_PERCENT = 10.0;
const int BLACKLIST_COUNT = 3;

const char* currentUserEnv = getenv("USER");
const string CURRENT_USERNAME = (currentUserEnv != nullptr) ? currentUserEnv : "root";
const char* sudoUser = getenv("SUDO_USER");
const string ADMIN_USERNAME = (sudoUser != nullptr) ? sudoUser : CURRENT_USERNAME;

const int MAX_STRIKES = 2;
const string BLACKLIST[BLACKLIST_COUNT] = {"virus_sim", "malware_test", "cryptominer"};
const int MAX_USERS = 10;

struct ProcessInfo {
    int pid;
    string user;
    string name;
    double memUsage;
};

struct UserStrike {
    string username;
    int strikeCount;
};


bool isBlacklisted(string processName);
void logIncident(ProcessInfo p, string reason);
void defendSystem(ProcessInfo p, bool lockAccount);
int addMemoryStrike(string targetUser);
void scanSnapshot(string filename);


int main() {
    cout << "[Agent] Starting security scan..." << endl;
    scanSnapshot("Logs/snapshot.txt");
    cout << "[Agent] Scan complete." << endl;
    return EXIT_SUCCESS;
}



bool isBlacklisted(string processName) {
    for (int i = 0; i < BLACKLIST_COUNT; i++) {
        if (processName == BLACKLIST[i]) {
            return true; 
        }
    }
    return false;
}

void logIncident(ProcessInfo p, string reason) {
    // open the log file in append mode
    ofstream logFile("Logs/incident_log.txt", ios::app);
    
    // write the incident details to the log file
    if (logFile.is_open()) {
        logFile << "ALERT | Reason: " << reason
                << " | User: " << p.user
                << " | Process: " << p.name
                << " (PID: " << p.pid << ")"
                << " | Memory: " << p.memUsage << "%" << endl;
        logFile.close();
    }
  
}

void defendSystem(ProcessInfo p, bool lockAccount) {
    //dont kill root or the current user running the porgram or the admin user
    if (p.user == "root" || p.user == CURRENT_USERNAME || p.user == ADMIN_USERNAME) {
        cout << "[SafeGuard] Ignored protected user: " << p.user << endl;
        return;
    }

    // Terminate the offending process immediately
    string killCommand = "kill -9 " + to_string(p.pid);
    system(killCommand.c_str());
    cout << "[Defense] Killed PID " << p.pid << " (" << p.name << ")" << endl;

    // Lock the user account if required
    if (lockAccount) {
        string lockCommand = "sudo passwd -l " + p.user;
        system(lockCommand.c_str());
        cout << "[Defense] Locked user account: " << p.user << endl;
    }
}


int addMemoryStrike(string targetUser) {
    UserStrike userStrike[MAX_USERS];
    int totalUsers = 0;
    int currentStrikes = 0;
    bool found = false;

    // Read existing "username strike_number" pairs from strikes.txt
    ifstream inFile("Logs/strikes.txt");
    while (totalUsers < MAX_USERS && 
        inFile >> userStrike[totalUsers].username >> userStrike[totalUsers].strikeCount) {
        if (userStrike[totalUsers].username == targetUser) {
            userStrike[totalUsers].strikeCount++;             
            currentStrikes = userStrike[totalUsers].strikeCount;
            found = true;
        }
        totalUsers++;
    }
    inFile.close();

    // If this user is not in strikes.txt yet, add them with 1 strike
    if (!found && totalUsers < MAX_USERS) {
        userStrike[totalUsers].username = targetUser;
        userStrike[totalUsers].strikeCount = 1;
        currentStrikes = 1;
        totalUsers++;
    }

    // Save the updated strike numbers back to strikes.txt (overwrites old file)
    ofstream outFile("Logs/strikes.txt");
    for (int i = 0; i < totalUsers; i++) {
        outFile << userStrike[i].username << " " << userStrike[i].strikeCount << endl;
    }
    outFile.close();

    return currentStrikes;
}

void scanSnapshot(string filename) {    
    ifstream inFile(filename);
    ProcessInfo p; 
    
    // read each line of the snapshot file and parse the process information
    while (inFile >> p.pid >> p.user >> p.name >> p.memUsage) {
        
        if (p.user == "root" || p.user == CURRENT_USERNAME || p.user == ADMIN_USERNAME) {
            continue;
        }
        if (isBlacklisted(p.name)) {
            logIncident(p, "Blacklisted Virus Signature");
            defendSystem(p, true);  
        }
        else if (p.memUsage > MAX_MEMORY_PERCENT) {
            int strikes = addMemoryStrike(p.user);

            if (strikes < MAX_STRIKES) {
                logIncident(p, "Memory Spike - Strike (" + to_string(strikes) + "/" 
                + to_string(MAX_STRIKES) + ") (Process Killed)");
                cout<<"Memory Spike - Strike (" + to_string(strikes) + "/" 
                + to_string(MAX_STRIKES) + ") (Process Killed)"<<endl;
                defendSystem(p, false); 
            
            } 
            else {
                logIncident(p, "Memory Spike - Strike (" + to_string(strikes) + "/"
                 + to_string(MAX_STRIKES) + ") (Account Locked)");
                cout<<"Memory Spike - Strike (" + to_string(strikes) + "/" 
                + to_string(MAX_STRIKES) + ") (Account Locked)"<<endl;
                defendSystem(p, true); 
            }
        }
    }
    inFile.close();
}