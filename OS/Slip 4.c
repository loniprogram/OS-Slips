Q1.Write the simulation program for demand paging and show the page
scheduling and total number of page faults according the MFU page
replacement algorithm. Assume the memory of n frames.
Reference String : 8, 5, 7, 8, 5, 7, 2, 3, 7, 3, 5, 9, 4, 6, 2

Ans :

#include<stdio.h>
#define MAX 20
int frames[MAX],ref[MAX],mem[MAX][MAX],faults,
 sp,m,n,count[MAX];
void accept()
{
 int i;
 printf("Enter no.of frames:");
 scanf("%d", &n);
 printf("Enter no.of references:");
 scanf("%d", &m);
 printf("Enter reference string:\n");
 for(i=0;i<m;i++)
 {
 printf("[%d]=",i);
 scanf("%d",&ref[i]);
 }
}
void disp()
{
 int i,j;
 for(i=0;i<m;i++)
 printf("%3d",ref[i]);
 printf("\n\n");
 for(i=0;i<n;i++)
 {
 for(j=0;j<m;j++)
 {
 if(mem[i][j])
 printf("%3d",mem[i][j]);
 else
 printf(" ");
 }
 printf("\n");
 }
 printf("Total Page Faults: %d\n",faults);
}
int search(int pno)
{
 int i;
 for(i=0;i<n;i++)
 {
 if(frames[i]==pno)
 return i;
 }
 return -1;
}
int get_mfu(int sp)
{
 int i,max_i,max=-9999;
 i=sp;
 do
 {
 if(count[i]>max)
 {
 max = count[i];
 max_i = i;
 }
 i=(i+1)%n;
 }while(i!=sp);
 return max_i;
}
void mfu()
{
 int i,j,k;
 for(i=0;i<m && sp<n;i++)
 {
 k=search(ref[i]);
 if(k==-1)
 {
 frames[sp]=ref[i];
 count[sp]++;
 faults++;
 sp++;
 for(j=0;j<n;j++)
 mem[j][i]=frames[j];
 }
 else
 count[k]++;

 }
 sp=0;
 for(;i<m;i++)
 {
 k = search(ref[i]);
 if(k==-1)
 {
 sp = get_mfu(sp);
 frames[sp] = ref[i];
 count[sp]=1;
 faults++;
 sp = (sp+1)%n;
 for(j=0;j<n;j++)
 mem[j][i] = frames[j];
 }
 else
 count[k]++;
 }
}
int main()
{
 accept();
 mfu();
 disp();
 return 0;
}


Q2.Write a program to implement the shell. It should display the command
prompt “myshell$”. Tokenize the command line and execute the given
command by creating the child process. Additionally it should interpret the
following commands.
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