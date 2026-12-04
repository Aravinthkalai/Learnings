/* Program to demonstrate wait and exit*/
/* Use of WNOHANG => This is a non blocking call to waitpid()*/
#include<stdio.h> 
#include<stdlib.h> 
#include<sys/wait.h> 
#include<unistd.h> 
#include <errno.h>

extern int errno;  

int main() 
{ 
    pid_t cpid; 
    pid_t cpid2; 
    pid_t ret_pid;
    int status = 0;
    cpid = fork();
    if(cpid == -1)
        exit(-1);           /* terminate child  depending on use case*/

    if(cpid == 0){ /* This is child process */
        printf("\nchild-1 executing  its pid = (%d)\n",getpid());
        sleep(10);

        printf("Child1 exited\n");
        exit(0);
    } 
    else{/* This is parent process*/    
        printf("\n Parent executing before wait() Parent pid is (%d)\n",getpid());
          ret_pid = waitpid(cpid, &status, WNOHANG);
        // ret_pid = waitpid(80, &status, WNOHANG);
        // ret_pid = waitpid(cpid, &status, 0);
        if (ret_pid == -1){
            perror("Error is:");
            printf("\n waitpid returned error (%d)\n",errno);
        }
        printf("\n cpid returned is (%d)\n",ret_pid);
        printf("\n status is (%d)\n",status);

        printf("\n Parent exited\n");
    }
  
    return 0; 
} 


#if 0
refer to below for details on errno
man errno

#endif
/*Output 1
Non blocking parent 
the parent won't wait unitl the child finishes it work
ret_pid = waitpid(cpid, &status, WNOHANG);
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc waitpid_4.c -o waitpid_4
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./waitpid_4 

 Parent executing before wait() Parent pid is (11528)

 cpid returned is (0)

 status is (0)

 Parent exited

child-1 executing  its pid = (11529)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ Child1 exited
^C
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

*/

/*Output 2
ret_pid = waitpid(80, &status, WNOHANG); 
// if we provide non exisiting PID that is 80, it will return -1 

vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./waitpid_4 

 Parent executing before wait() Parent pid is (11284)

Error is:: No child processes
child-1 executing  its pid = (11285)

 waitpid returned error (10)

 cpid returned is (-1)

 status is (0)

 Parent exited
vboxuser@ubuntu:~/Desktop/sys_prog_code$ Child1 exited  --> child1 exitis here
^C
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

*/


/*Output 3
    ret_pid = waitpid(cpid, &status, 0);
    Waits until cpid finishes it work then parent 
    wil execute
    vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc waitpid_4.c -o waitpid_4
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./waitpid_4 

 Parent executing before wait() Parent pid is (11397)

child-1 executing  its pid = (11398)
Child1 exited

 cpid returned is (11398)

 status is (0)

 Parent exited
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/
