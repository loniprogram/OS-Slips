Q1.Write the simulation program for demand paging and show the page
scheduling and total number of page faults according the MRU page
replacement algorithm. Assume the memory of n frames.
Reference String : 8, 5, 7, 8, 5, 7, 2, 3, 7, 3, 5, 9, 4, 6, 2

Ans :

#include<stdio.h>
int frame[5][2],nf;
int searchFrames(int sv)
{
 int x;
 for(x=0;x<nf;x++)
 {
 if(sv==frame[x][0])
 {
    return x;
 }
 }
 return -2;
}
void displayMemory()
{
 int i;
 printf("\n\nFrame Contains |");
 for(i=0;i<nf;i++)
 printf(" %d | ",frame[i][0]);
}
int findFreeFrame()
{
 int i,max=frame[0][1],ri=0;
 for(i=0;i<nf;i++)
 {
 if(frame[i][1]==-1)
 {
 return i;
 }
 }
 for(i=0;i<nf;i++)
 {
 if(max<frame[i][1])
 {
 max=frame[i][1];
 ri=i;
 }
 }
 return ri;
}
 int main()
{
 int rs[]={12,15,12,18,6,8,11,12,19,12,6,8,12,15,19,8};
 int ts=0;
 int n=16,i,j,pf=0,srch,insert_index;
 printf("Enter how many frames");
 scanf("%d",&nf);
 for(i=0;i<nf;i++)
 {
 for(j=0;j<2;j++)
 frame[i][j]=-1;
 }
 displayMemory();
 for(i=0;i<n;i++)
 {
 srch=searchFrames(rs[i]);
 if(srch==-2)
 {
 pf++;
 insert_index=findFreeFrame();
 frame[insert_index][0]=rs[i];
 frame[insert_index][1]=ts++;
 }
 else
 {
 frame[srch][1]=ts++;
 }

 displayMemory();
 }
 printf("\n\nTotal Page Faults Occured is %d\n",pf);
}



Q2.Write a programto implement the shell. It should display the command prompt
“myshell$”. Tokenize the command line and execute the given command by
creating the child process. Additionally it should interpret the following
commands.
myshell$ search f filename pattern :- To display first occurrence of
 pattern in the file.
myshell$ search a filename pattern :- To search all the occurrence of
 pattern in the file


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




