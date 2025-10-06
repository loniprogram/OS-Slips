Q1.Write the simulation program for demand paging and show the page
scheduling and total number of page faults according the LRU page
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
 int i,min=frame[0][1],ri=0;
 for(i=0;i<nf;i++)
 {
 if(frame[i][1]==-1)
 {
 return i;
 }
 }
 for(i=0;i<nf;i++)
 {
 if(min>frame[i][1])
 {
 min=frame[i][1];
 ri=i;
 }
 }
 return ri;
}
 int main()
{
 int rs[]={3,5,7,2,5,1,2,3,1,3,5,3,1,6,2};
 int ts=0;
 int n=15,i,j,pf=0,srch,insert_index;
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


Q2.Write a program to implement the shell. It should display the command
prompt “myshell$”. Tokenize the command line and execute the given following
command by creating the child process. Additionally it should interpret the
‘list’ commands as
myshell$ list f dirname :- To print names of all the files in current
 directory.
myshell$ list n dirname :- To print the number of all entries in the current
 directory

Ans :


#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
void make_toks(char *s, char *tok[])
{
 int i=0;
 char *p;
 p = strtok(s," ");
 while(p!=NULL)
 { tok[i++]=p;
 p=strtok(NULL," ");
 }
 tok[i]=NULL;
}
void list(char *dn, char op)
{
 DIR *dp;
 struct dirent *entry;
 int dc=0,fc=0;
 dp = opendir(dn);
 if(dp==NULL)
 {
 printf("Dir %s not found.\n",dn);
 return;
 }
 switch(op)
 {
 case 'f':
 while(entry=readdir(dp))
 {
 if(entry->d_type==DT_REG)
 printf("%s\n",entry->d_name);
 } break;
 case 'n':
 while(entry=readdir(dp))
 {
 if(entry->d_type==DT_DIR) dc++;
 if(entry->d_type==DT_REG) fc++;
 }
 printf("%d Dir(s)\t%d File(s)\n",dc,fc);
 break;
 case 'i':
 while(entry=readdir(dp))
 {
 if(entry->d_type==DT_REG)
 printf("%s\t%lu\n",entry->d_name,entry->d_fileno);
 }
 }
 closedir(dp);
}
int main() {
 char buff[80],*args[10];
 int pid;
 while(1)
 {
 printf("myshell$");
 fflush(stdin);
 fgets(buff,80,stdin);
 buff[strlen(buff)-1]='\0';
 make_toks(buff,args);
 if(strcmp(args[0],"list")==0)
 list(args[2],args[1][0]);
 else
 {
 pid = fork();
 if(pid>0)
 wait();
 else
 {
 if(execvp(args[0],args)==-1)
 printf("Bad command.\n");
 }
 }
 }
 return 0;
} 