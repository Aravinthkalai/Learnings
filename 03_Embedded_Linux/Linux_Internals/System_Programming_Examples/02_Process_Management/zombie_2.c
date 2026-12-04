/*
Demonstrate Zombie process
run command on terminal - ps aux | grep Z

Note: A zombie process can be removed by its parent by executing a wait/waitpid
*/

#include <stdio.h> 
#include <sys/types.h> 
#include <unistd.h> 
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() 
{ 
  
    pid_t id;
    printf("Parent Process : Executed by parent process before fork() - PID = (%d)\n",getpid()); 
    id = fork();  // from this point of code, the child and parent process both execute 
    if (id < 0 ){
        printf("\nfork failed\n");
        exit(-1);
    }
    if(id > 0){ /*Parent process*/
        sleep(10);
        printf("\n run ps aux | grep Z\n");
        waitpid(id,NULL,0);
        printf("\nParent Process: I have created child process withID = (%d)\n",id);
        sleep(6);
        printf("\n Paren process exited\n");

    }else
    { /* Child process*/
        sleep(5);
        printf("\nchild process id is (%d)\n",getpid());
        printf("\nThe creator of child process is (%d)\n",getppid());
    }
  
    return 0; 
} 
/*Output
Terminal 1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./zombie_2
Parent Process : Executed by parent process before fork() - PID = (13059)

child process id is (13060)

The creator of child process is (13059)

 run ps aux | grep Z

Parent Process: I have created child process withID = (13060)

 Paren process exited
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 


Terminel 2  run ps aux | grep Z
vboxuser@ubuntu:~/Desktop$ ps aux | grep Z
USER         PID %CPU %MEM    VSZ   RSS TTY      STAT START   TIME COMMAND
vboxuser   13060  0.0  0.0      0     0 pts/0    Z+   10:44   0:00 [zombie_2] <defunct>
vboxuser   13104  0.0  0.0  17820  2372 pts/1    S+   10:44   0:00 grep --color=auto Z
vboxuser@ubuntu:~/Desktop$ ps aux | grep Z
USER         PID %CPU %MEM    VSZ   RSS TTY      STAT START   TIME COMMAND
vboxuser   13166  0.0  0.0  17820  2368 pts/1    S+   10:44   0:00 grep --color=auto Z
vboxuser@ubuntu:~/Desktop$ 

*/