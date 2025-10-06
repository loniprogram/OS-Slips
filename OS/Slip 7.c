Q1. Write the simulation program for demand paging and show the page
scheduling and total number of page faults according the Optimal page
replacement algorithm. Assume the memory of n frames.
Reference String : 7, 5, 4, 8, 5, 7, 2, 3, 1, 3, 5, 9, 4, 6, 2


Ans :

#include<stdio.h>
int main()
{
 int no_of_frames, no_of_pages, frames[10], pages[30], temp[10], flag1,
flag2, flag3, i, j, k, pos, max, faults = 0;
 printf("Enter number of frames: ");
 scanf("%d", &no_of_frames);

 printf("Enter number of pages: ");
 scanf("%d", &no_of_pages);

 printf("Enter page reference string: ");

 for(i = 0; i < no_of_pages; ++i){
 scanf("%d", &pages[i]);
 }

 for(i = 0; i < no_of_frames; ++i){
 frames[i] = -1;
 }

 for(i = 0; i < no_of_pages; ++i){
 flag1 = flag2 = 0;

 for(j = 0; j < no_of_frames; ++j){
 if(frames[j] == pages[i]){
 flag1 = flag2 = 1;
 break;
 }
 }

 if(flag1 == 0){
 for(j = 0; j < no_of_frames; ++j){
 if(frames[j] == -1){
 faults++;
 frames[j] = pages[i];
 flag2 = 1;
 break;
 }
 }
 }

 if(flag2 == 0){
 flag3 =0;

 for(j = 0; j < no_of_frames; ++j){
 temp[j] = -1;

 for(k = i + 1; k < no_of_pages; ++k){
 if(frames[j] == pages[k]){
 temp[j] = k;
 break;
 }
 }
 }

 for(j = 0; j < no_of_frames; ++j){
 if(temp[j] == -1){
 pos = j;
 flag3 = 1;
 break;
 }
 }

 if(flag3 ==0){
 max = temp[0];
 pos = 0;

 for(j = 1; j < no_of_frames; ++j){
 if(temp[j] > max){
 max = temp[j];
 pos = j;
 }
 }
 }
frames[pos] = pages[i];
faults++;
 }
 printf("\n");
 for(j = 0; j < no_of_frames; ++j){
 printf("%d\t", frames[j]);
 }
 }
 printf("\n\nTotal Page Faults = %d", faults);

 return 0;
} 


Q2.Write a program to implement shell. It should display the command prompt
“myshell$”. Tokenize the command line and execute the given command by
creating the child process. Additionally it should interpret the following
commands.
myshell$ search a filename pattern :- To search all the occurrence of
 pattern in the file.
myshell$ search c filename pattern :- To count the number of occurrence
 of pattern in the file.



 Ans :

 #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#define MAX_CMD_LEN 1024
#define MAX_ARGS 100
void execute_command(char **args) {
 pid_t pid = fork();
 if (pid < 0) {
 perror("Fork failed");
 exit(EXIT_FAILURE);
 } else if (pid == 0) {

 if (execvp(args[0], args) < 0) {
 perror("Execution failed");
 exit(EXIT_FAILURE);
 }
 } else {
 // Parent process
 wait(NULL);
 }
}
void tokenize_input(char *input, char **args) {
 int index = 0;
 char *token = strtok(input, " \n");
 while (token != NULL) {
 args[index++] = token;
 token = strtok(NULL, " \n");
 }
 args[index] = NULL; // Null-terminate the array of arguments
}
int main() {
 char input[MAX_CMD_LEN];
 char *args[MAX_ARGS];
 while (1) {
 printf("myshell$ "); // Display the prompt
 if (fgets(input, sizeof(input), stdin) == NULL) {
 perror("fgets failed");
 continue;
 }

 if (strlen(input) == 1) continue;

 tokenize_input(input, args);

 if (strcmp(args[0], "exit") == 0) {
 exit(0);
 }

 else if (strcmp(args[0], "cd") == 0) {
 if (args[1] == NULL) {
 fprintf(stderr, "cd: missing argument\n");
 } else {
 if (chdir(args[1]) != 0) {
 perror("cd failed");
 }
 }
 } else {

 execute_command(args);
 }
 }
 return 0;
}




