#include <stdio.h> 
#include <sys/types.h> 
#include <unistd.h> 
#include <stdlib.h>

int main() 
{ 
  
    pid_t id;
    printf("Parent Process : Executed by parent process before fork() - PID = (%d)\n",getpid()); 
    id = fork();  // from this point of code, the child and parent process both execute 

    /*
        The moment fork() is called, from that line onwards
        two independent processes run the same remaining code.

        Parent always gets child's PID from fork() (id > 0)
        Child always gets 0 from fork() (id = 0) to identify itself.

        After fork(), which process runs first (parent or child)
        is decided by kernel scheduler — order is NOT guaranteed.

        Based on id value, we split the code:
        what parent needs to do and what child needs to do.
    */


    if (id < 0 ){
        printf("\nfork failed\n");
        exit(-1);
    }
    if(id > 0){
        printf("\nParent Process: I have created child process withID = (%d)\n",id);

    }else
    {
        printf("\nI am child process,  id value is (%d)\n",id) ;
        printf("\nchild process id is (%d)\n",getpid());
        printf("\nThe creator of child process is (%d)\n",getppid());
    }
  
    return 0; 
} 
/*Output
vboxuser@ubuntu:~/Desktop$ gcc fork_1.c -o fork_1
vboxuser@ubuntu:~/Desktop$ ./fork_1
Parent Process : Executed by parent process before fork() - PID = (7177)

Parent Process: I have created child process withID = (7178)

I am child process,  id value is (0)

child process id is (7178)

The creator of child process is (7177)
vboxuser@ubuntu:~/Desktop$ 
 
*/