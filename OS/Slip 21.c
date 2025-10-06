Q.1 Write a C Program to create a child process using fork (), display parent and
child process id. Child process will display the message “I am Child Process”
and the parent process should display “I am Parent Process”

Ans :

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
int main()
{
 int pid = fork();
 if (pid > 0) {
 printf("I am Parent process\n");
 printf("ID : %d\n\n", getpid());
 }
 else if (pid == 0) {
 printf("I am Child process\n");
 printf("ID: %d\n", getpid());
 }
 else {
 printf("Failed to create child process");
 }
 return 0;
}



Q.2 Write a C program to simulate Preemptive Priority scheduling. The arrival
time and first CPU-burst and priority for different n number of
processes should be input to the algorithm. Assume the fixed IO
waiting time (2 units). The next CPU-burst should be generated randomly. The
output should give Gantt chart, turnaround time and waiting time for each
process. Also find the average waiting time and turnaround time.

Ans :

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_PROCESSES 10
typedef struct {
 int arrival_time;
 int burst_time;
 int priority;
 int waiting_time;
 int turnaround_time;
} Process;
void generate_next_burst(Process *p) {
 p->burst_time = rand() % 10 + 1;
}
void preemptive_priority_scheduling(Process p[], int n) {
 int current_time = 0;
 int i, j;
 Process temp;

for (i = 0; i < n; i++) {
for (j = i + 1; j < n; j++) {
if (p[i].arrival_time > p[j].arrival_time || (p[i].arrival_time == p[j].arrival_time && p[i].priority < p[j].priority)) {
 temp = p[i];
 p[i] = p[j];
 p[j] = temp;
 }
 }
}
 printf("Gantt Chart:\n");
 for (i = 0; i < n; i++) {
 printf("P%d | ", i);
 while (p[i].burst_time > 0) {
 current_time++;
 p[i].burst_time--;
 printf("%d ", current_time);
 if (p[i].burst_time == 0) {
 p[i].turnaround_time = current_time - p[i].arrival_time;
 p[i].waiting_time = p[i].turnaround_time - p[i].burst_time;
 printf("| ");
 }
 for (j = i + 1; j < n; j++) {
 if (p[j].arrival_time <= current_time && p[j].priority > p[i].priority) {
 temp = p[i];
 p[i] = p[j];
 p[j] = temp;
 i--;
 break;
 }
 }
 }
 printf("\n");
 }
 printf("Process\tTurnaround Time\tWaiting Time\n");
 for (i = 0; i < n; i++) {
 printf("P%d\t%d\t\t%d\n", i, p[i].turnaround_time, p[i].waiting_time);
 }
 int total_turnaround_time = 0, total_waiting_time = 0;
 for (i = 0; i < n; i++) {
 total_turnaround_time += p[i].turnaround_time;
 total_waiting_time += p[i].waiting_time;
 }
 printf("Average Turnaround Time: %.2f\n", (float)total_turnaround_time / n);
 printf("Average Waiting Time: %.2f\n", (float)total_waiting_time / n);
}
int main() {
 int n;
 printf("Enter the number of processes: ");
 scanf("%d", &n);
 Process p[n];
 for (int i = 0; i < n; i++) {
 printf("Enter arrival time, burst time, and priority for process P%d: ", i);
 scanf("%d %d %d", &p[i].arrival_time, &p[i].burst_time, &p[i].priority);
 }
 srand(time(NULL));
 preemptive_priority_scheduling(p, n);
 return 0;
}