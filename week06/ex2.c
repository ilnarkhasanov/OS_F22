#include <stdio.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>

struct Process {
    int arrival_time;
    int burst_time;
    int index;

    int completion_time;
    int turnaround_time;
    int waiting_time;
};

void swap(struct Process* a, struct Process* b){
    struct Process tmp;
    tmp = *a;
    *a = *b;
    *b = tmp;
}

int main(){
    int n;
    fputs("Enter the number of processes: ", stdout);
    fscanf(stdin, "%d", &n);

    struct Process processes[n];

    int index_of_first = 0;
    int first_come_index = 0;
    int min_arrival_time = INT_MAX;

    for (int i = 0; i < n; i++){
        fputs("Enter the arrival and burst times respectively: ", stdout);
        fscanf(stdin, "%d %d", 
                &processes[i].arrival_time, 
                &processes[i].burst_time);
        processes[i].index = i;
    }

    // Sorting the processes by arrival time

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (processes[j].arrival_time > processes[j + 1].arrival_time)
                swap(&processes[j], &processes[j + 1]);


    for (int i = 0; i < n - 1; i++){
        for (int j = 0; j < n - i - 1; j++){
            if (processes[j].arrival_time == processes[j + 1].arrival_time
                && processes[j].burst_time > processes[j + 1].burst_time){
                swap(&processes[j], &processes[j + 1]);
            }
        }
    }

    int total_time = 0;

    for (int i = 0; i < n; i++){
        if (processes[i].arrival_time >= total_time){
            total_time = processes[i].arrival_time;
            processes[i].waiting_time = 0;
        }
        else{
            processes[i].waiting_time = total_time - processes[i].arrival_time;
        }

        total_time += processes[i].burst_time;
        processes[i].turnaround_time = total_time - processes[i].arrival_time;

        printf("Process %d\n", processes[i].index);
        printf("Completion time: %d\n", total_time);
        printf("Turnaround time: %d\n", processes[i].turnaround_time);
        printf("Waiting time: %d\n\n", processes[i].waiting_time);
    }

    double avg_turnaround_time = 0;
    double avg_waiting_time = 0;

    for (int i = 0; i < n; i++){
        avg_turnaround_time += processes[i].turnaround_time / n;
        avg_waiting_time += processes[i].waiting_time / n;
    }

    printf("Average turnaround time: %.3f\n", avg_turnaround_time);
    printf("Average waiting time: %.3f\n", avg_waiting_time);
}