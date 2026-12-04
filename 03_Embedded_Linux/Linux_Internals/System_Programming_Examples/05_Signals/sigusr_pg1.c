/* Demo to show SIGUSR signal between child-parent process*/

#include<stdio.h> 
#include<stdlib.h> 
#include<sys/wait.h> 
#include<unistd.h> 
  

static void signal_handler (int signo)
{
    if (signo == SIGUSR1)
        printf ("Parent: Caught SIGUSR1 in parent!\n");
}

int main() 
{ 
    pid_t cpid; 
    int status = 0;
    int num  = 5;
    cpid = fork();
    if(cpid == -1)
        exit(-1);           /* terminate */

    if(cpid == 0){
        printf("\nChild: Before exec\n");
        execl("./sigusr_pg2","arg1","arg2",NULL);
        printf("\n Child: line is not printed\n");
    } 
    else{   
        if (signal (SIGUSR1, signal_handler) == SIG_ERR) {
            fprintf (stderr, "Cannot handle SIGUSR1!\n");
            exit (-1);
        }
 
        printf("\nParent: Parent executing before wait(), child process created by parent is = (%d)\n",cpid);
        sleep(2);
        /*SIGUSR are not controller by kernel these are user controlled signals*/
        kill(cpid,SIGUSR2);
        cpid = wait(&status); /* waiting for child process to exit*/
        printf("\nParent: wait() in parent done\nParent pid = %d\n", getpid()); 
        printf("\nParent: cpid returned is (%d)\n",cpid);
        printf("\nParent: status is (%d)\n",status);
    }
  
    return 0; 
} 

/*Output 
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./sigusr_pg1 

Parent: Parent executing before wait(), child process created by parent is = (5037)

Child: Before exec
Child: I am new process called by execl() 
Child: new program pid  = (5037)

Child: argv[0] = (arg1)

Child: argv[1] = (arg2)
Child: Caught SIGUSR2 in child!

Child: sending sigusr1 to parent
Parent: Caught SIGUSR1 in parent!

Child: exiting

Parent: wait() in parent done
Parent pid = 5036

Parent: cpid returned is (5037)

Parent: status is (0)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/
