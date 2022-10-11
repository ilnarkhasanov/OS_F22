#include <stdio.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>

struct Process {
    int arrival_time;
    int burst_time;
    int index;

    int completed_seconds;

    int completion_time;
    int turnaround_time;
    int waiting_time;

    bool added;
    bool completed;
};

void initialize_queue(int (*ptr_to_queue)[], size_t queue_size){
    // Filling the default values in queue
    for (int queue_index = 0; queue_index < queue_size; queue_index++){
        (*ptr_to_queue)[queue_index] = -1;
    }
}

bool queue_is_empty(int (*ptr_to_queue)[], size_t queue_size){
    for (int queue_index = 0; queue_index < queue_size; queue_index++){
        if ((*ptr_to_queue)[queue_index] != -1){
            return false;
        }
    }
    return true;
}

void print_queue(int (*ptr_to_queue)[], size_t queue_size){
    printf("Queue: ");
    for (int i = 0; i < queue_size; i++){
        printf("%d ", (*ptr_to_queue)[i]);
    }
    printf("\n");
}

void add_to_queue(int (*ptr_to_queue)[], size_t queue_size, int element_to_add){
    // if (queue_is_empty(ptr_to_queue, queue_size)){
    //     (*ptr_to_queue)[queue_size - 1] = 0;
    // }

    // for (int i = 0; i < queue_size; i++){
    //     if ((*ptr_to_queue)[i] == element_to_add - 1){
    //         for (int j = 0; j < i; j++){
    //             (*ptr_to_queue)[j] = (*ptr_to_queue)[j + 1];
    //         }

    //         (*ptr_to_queue)[i] = element_to_add;
    //     }
    // }

    int shifted_index = queue_size;
    for (int i = 0; i < queue_size; i++){
        if ((*ptr_to_queue)[i] == element_to_add - 1){
            shifted_index = i;
            break;
        }
    }

    // Shifting
    for (int i = 0; i < shifted_index; i++){
        (*ptr_to_queue)[i] = (*ptr_to_queue)[i + 1];
    }

    // Adding the element
    (*ptr_to_queue)[shifted_index] = element_to_add;
}

int get_top_index_of_queue(int (*ptr_to_queue)[], size_t queue_size){
    for (int queue_index = 0; queue_index < queue_size; queue_index++){
        if ((*ptr_to_queue)[queue_index] != -1){
            return queue_index;
        }
    }
    return -1;
}

void increment_waiting_time(struct Process (*processes_ptr)[], int (*ptr_to_queue)[], size_t queue_size, int increment_on, int except){
    for (int queue_index = 0; queue_index < queue_size; queue_index++){
        if (queue_index == except || (*ptr_to_queue)[queue_index] == -1){ continue; }

        (*processes_ptr)[(*ptr_to_queue)[queue_index]].waiting_time += increment_on;
    }
}

void increment_completed_time(struct Process (*processes_ptr)[], int (*ptr_to_queue)[], size_t queue_size, int increment_on, int queue_index){
    (*processes_ptr)[(*ptr_to_queue)[queue_index]].completed_seconds += increment_on;
}

void push_top_to_end_of_queue(int (*ptr_to_queue)[], size_t queue_size){
    int top_index = get_top_index_of_queue(ptr_to_queue, queue_size);
    int top_element = (*ptr_to_queue)[top_index];
    for (size_t i = top_index + 1; i < queue_size; i++)
    {
        (*ptr_to_queue)[i - 1] = (*ptr_to_queue)[i];
    }
    (*ptr_to_queue)[queue_size - 1] = top_element;
}

void remove_completed_processes(struct Process (*processes_ptr)[], int (*ptr_to_queue)[], size_t queue_size, int total_time){
    for (size_t process_index = 0; process_index < queue_size; process_index++)
    {
        if ((*ptr_to_queue)[process_index] == -1) { continue; }

        int completed_seconds = (*processes_ptr)[(*ptr_to_queue)[process_index]].completed_seconds;
        int burst_time = (*processes_ptr)[(*ptr_to_queue)[process_index]].burst_time;

        if (completed_seconds == burst_time){
            (*processes_ptr)[(*ptr_to_queue)[process_index]].turnaround_time = 
                            (*processes_ptr)[(*ptr_to_queue)[process_index]].waiting_time + 
                            (*processes_ptr)[(*ptr_to_queue)[process_index]].burst_time;
            
            printf("Process %d\n", (*processes_ptr)[(*ptr_to_queue)[process_index]].index);
            printf("Completion time: %d\n", total_time);
            printf("Turnaround time: %d\n", (*processes_ptr)[(*ptr_to_queue)[process_index]].turnaround_time);
            printf("Waiting time: %d\n\n", (*processes_ptr)[(*ptr_to_queue)[process_index]].waiting_time);

            for (size_t i = process_index; i > 0; i--){
                (*ptr_to_queue)[i] = (*ptr_to_queue)[i - 1];
            }
            (*ptr_to_queue)[0] = -1;

            (*processes_ptr)[(*ptr_to_queue)[process_index]].completed = true;
        }
    }
}

void RENDER_WAITING_TIMES(struct Process (*processes_ptr)[], size_t queue_size){
    for (int queue_index = 0; queue_index < queue_size; queue_index++){
        printf("%d ", (*processes_ptr)[queue_index].waiting_time);
    }
    printf("\n");
}

void RENDER_COMPLETED_TIMES(struct Process (*processes_ptr)[], size_t queue_size){
    for (int queue_index = 0; queue_index < queue_size; queue_index++){
        printf("%d ", (*processes_ptr)[queue_index].completed_seconds);
    }
    printf("\n\n");
}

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
        processes[i].waiting_time = 0;
        processes[i].completed_seconds = 0;
        processes[i].added = false;
        processes[i].completed = false;
    }

    int quantum;
    fputs("Enter the quantum: ", stdout);
    fscanf(stdin, "%d", &quantum);

    // Sorting the processes by arrival time
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (processes[j].arrival_time > processes[j + 1].arrival_time)
                swap(&processes[j], &processes[j + 1]);

    int total_time = 0;

    // Creating the queue where we will store the indexes of processes
    int processes_queue[n];
    initialize_queue(&processes_queue, n);

    // Adding first processes to queue
    int first_process_starts_at = processes[0].arrival_time;
    total_time += processes[0].arrival_time;
    for (int process_index = 0; process_index < n; process_index++){
        if (processes[process_index].arrival_time == first_process_starts_at){
            add_to_queue(&processes_queue, n, processes[process_index].index);
            processes[process_index].added = true;
        }
    }

    while (!queue_is_empty(&processes_queue, n))
    // for (int r = 0; r <= 20; r++)
    {
        int top_index = get_top_index_of_queue(&processes_queue, n);

        // Process is done a bit
        increment_waiting_time(&processes, &processes_queue, n, quantum, top_index);
        increment_completed_time(&processes, &processes_queue, n, quantum, top_index);

        // Checking for others

        total_time += quantum;

        for (int process_index = 0; process_index < n; process_index++){
            if (process_index == processes_queue[top_index]) { continue; }

            // printf("%d %d\n", total_time, processes[process_index].arrival_time);
            if (total_time >= processes[process_index].arrival_time && 
                !processes[process_index].added &&
                !processes[process_index].completed){
                add_to_queue(&processes_queue, n, processes[process_index].index);
                processes[process_index].added = true;
            }
        }

        push_top_to_end_of_queue(&processes_queue, n);
        remove_completed_processes(&processes, &processes_queue, n, total_time);

        // printf("Total time: %d\n", total_time);
        // print_queue(&processes_queue, n);
        // RENDER_WAITING_TIMES(&processes, n);
        // RENDER_COMPLETED_TIMES(&processes, n);
    }


    double avg_turnaround_time = 0;
    double avg_waiting_time = 0;

    for (int i = 0; i < n; i++){
        avg_turnaround_time += processes[i].turnaround_time / n;
        avg_waiting_time += processes[i].waiting_time / n;
    }

    printf("Average turnaround time: %.3f\n", avg_turnaround_time);
    printf("Average waiting time: %.3f\n", avg_waiting_time);












    // increment_waiting_time(&processes, &processes_queue, n, quantum, get_top_index_of_queue(&processes_queue, n));

    // print_queue(&processes_queue, n);
    // increment_completed_time(&processes, &processes_queue, n, quantum, get_top_index_of_queue(&processes_queue, n));
    // print_queue(&processes_queue, n);

    // RENDER_WAITING_TIMES(&processes, n);
    // RENDER_COMPLETED_TIMES(&processes, n);

    


















    // double avg_turnaround_time = 0;
    // double avg_waiting_time = 0;

    // for (int i = 0; i < n; i++){
    //     avg_turnaround_time += processes[i].turnaround_time / n;
    //     avg_waiting_time += processes[i].waiting_time / n;
    // }

    // printf("Average turnaround time: %.3f\n", avg_turnaround_time);
    // printf("Average waiting time: %.3f\n", avg_waiting_time);
}