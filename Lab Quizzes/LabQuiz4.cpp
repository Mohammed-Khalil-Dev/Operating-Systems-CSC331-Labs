#include <iostream>

const int MAX_NUMBER_OF_PROCESS = 20;
int	number_of_process;
int burst_time[MAX_NUMBER_OF_PROCESS];
int wait_time[MAX_NUMBER_OF_PROCESS];
int arrival_time[MAX_NUMBER_OF_PROCESS];
int total_wait_time;
double	avarage_wait_time;

void getData();  
void calTime();  
void shortestJobFirst();
using namespace std;

int	main()	{
    getData();  
    shortestJobFirst(); 
    calTime();  
    return 0;
}

void shortestJobFirst()	{
    // Bubble sort by arrival_time ascending
    for (int i = 0; i < number_of_process - 1; i++) {
        for (int j = 0; j < number_of_process - 1 - i; j++) {
            if (arrival_time[j] > arrival_time[j + 1]) {
                swap(burst_time[j], burst_time[j + 1]);
                swap(arrival_time[j], arrival_time[j + 1]);
            }
        }
    }

    cout<<"\n-----------------------------------------------";
    cout<<"\n\n	Sequence of Process	Execution with SJF";  
    cout<<"\n-----------------------------------------------";

    int current_time = 0;
    for(int i=0; i<number_of_process; i++){
        if (current_time < arrival_time[i]) {
            current_time = arrival_time[i];
        }

        int shortest = i;
        //find the shortest job after that is ready(reached arrival time).
        for (int j = i + 1; j < number_of_process; j++) {
            if (arrival_time[j] <= current_time && burst_time[j] < burst_time[shortest]) {
                shortest = j;
            }
        }
        //shift all to the right(to preserve first in order) and place shortest at next to excute.
        int temp_bt = burst_time[shortest];
        int temp_at = arrival_time[shortest];
        for (int k = shortest; k > i; k--) {
            burst_time[k] = burst_time[k - 1];
            arrival_time[k] = arrival_time[k - 1];
        }
        burst_time[i] = temp_bt;
        arrival_time[i] = temp_at;

        

        cout<<"\n\tBurst time for process p"<<i+1<<"= ";  
        cout<<burst_time[i];

        current_time += burst_time[i];
    }
    cout<<"\n-----------------------------------------------";
}



void calTime() {

    int current_time = 0;
    total_wait_time = 0;
    for (int i = 0; i < number_of_process; i++) {
        if (current_time < arrival_time[i]) {
            current_time = arrival_time[i];
        }

        // Non-preemptive waiting time = Start Time - Arrival Time
        wait_time[i] = current_time - arrival_time[i];
        total_wait_time += wait_time[i];

        current_time += burst_time[i];
    }

    //display
    cout<<"\n Process\t|\t Burst Time \t|\t Waiting	time";  
    cout<<"\n---------	\t-\t---------\t-\t------------";

    for	(int i=0; i<number_of_process; i++){
        cout<<"\nProcess-"<<i+1<<"\t|\t"<<burst_time[i]<<"\t\t|\t\t"<<wait_time[i];
    }
    avarage_wait_time=(double) total_wait_time / number_of_process;
    cout<<"\n\n\t Average Waiting Time = "<<avarage_wait_time << endl;
        
}


void getData()	{  
    int	i;
    cout<<"pl. Enter no. of processes (max:19):";  
    cin>>number_of_process;
    for(i=0; i<number_of_process; i++)	{
        cout<<"Enter The Burst Time for Process p"<<i+1<<"=	";  
        cin>>burst_time[i];
        cout<<"Enter The Arrival Time for Process p"<<i+1<<"= ";  
        cin>>arrival_time[i];
    }
    
    
}
   