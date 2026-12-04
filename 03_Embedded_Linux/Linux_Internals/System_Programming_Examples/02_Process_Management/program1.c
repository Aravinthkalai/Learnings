#include<stdio.h> 
#include<stdlib.h> 
#include<sys/wait.h> 
#include<unistd.h> 
  
int main() 
{ 
    pid_t cpid; 
    int status = 0;
    int num  = 5;
    cpid = fork();
    if(cpid == -1)
        exit(0);           /* terminate child */

    if(cpid == 0){
        printf("\nBefore exec\n");
        execl("./program2","arg1","arg2",NULL);
        printf("\n line is not printed\n");
    } 
    else{    
        printf("\n Parent executing before wait(), child process created by parent is = (%d)\n",cpid);
        cpid = wait(&status); /* waiting for child process to exit*/
        printf("\n wait() in parent done\nParent pid = %d\n", getpid()); 
        printf("\n cpid returned is (%d)\n",cpid);
        printf("\n status is (%d)\n",status);
    }
  
    return 0; 
} 

/*Output of program1.c
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc program1.c -o program1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc program2.c -o program2
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./program1 
Parent executing before wait(), child process created by parent is = (4897)
Before exec
I am new process called by execl() new program pid  = (4897)
argv[0] = (arg1)
argv[1] = (arg2) 
wait() in parent done // after 20 sec it will return to parent
Parent pid = 4896
cpid returned is (4897)
status is (0)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/