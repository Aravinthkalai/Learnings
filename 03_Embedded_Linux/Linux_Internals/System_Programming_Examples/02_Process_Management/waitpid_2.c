/* Program to demonstrate wait and exit*/

#include<stdio.h> 
#include<stdlib.h> 
#include<sys/wait.h> 
#include<unistd.h> 
  
int main() 
{ 
    pid_t cpid; 
    pid_t cpid2; 
    pid_t ret_pid;
    int status = 0;
    cpid = fork();
    if(cpid == -1)
        exit(-1);           /* terminate child  depending on use case*/

    if(cpid == 0){
        printf("\nchild-1 executing  its pid = (%d)\n",getpid());
        sleep(10);

        printf("Child1 exited\n");
        exit(0);
    } 
    else{    
        
        cpid2 = fork();
        if(cpid2 == -1){
            exit(-1);
        }
        if(cpid2 == 0){
            printf("\nchild-2 executing  its pid = (%d)\n",getpid());
            sleep(5);
            printf("Child2 exited\n");
            exit(1);
        }

        printf("\n Parent executing before wait() Parent pid is (%d)\n",getpid());
        //ret_pid = wait(&status);
        ret_pid = waitpid(cpid2, &status, 0);
        printf("\n cpid returned is (%d)\n",ret_pid);
        printf("\n status is (%d)\n",status);

        // ret_pid = wait(&status);
        ret_pid = waitpid(cpid, &status, 0);
        printf("\n cpid returned is (%d)\n", ret_pid);
        printf("\n status is (%d)\n",status);

        printf("\n Parent exited\n");
    }
  
    return 0; 
} 
/*Output 1 -->ret_pid = wait(&status);
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./waitpid_2 

 Parent executing before wait() Parent pid is (10351)

child-1 executing  its pid = (10352)

child-2 executing  its pid = (10353)
Child2 exited

 cpid returned is (10353)

 status is (256)
Child1 exited

 cpid returned is (10352)

 status is (0)

 Parent exited
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/

/*
Output 2 -->ret_pid = waitpid(cpid, &status, 0);
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./waitpid_2 


 Parent executing before wait() Parent pid is (10469)
child-1 executing  its pid = (10470)

child-2 executing  its pid = (10471)
Child2 exited

 cpid returned is (10471)

 status is (256)
Child1 exited

 cpid returned is (10470)

 status is (0)

 Parent exited
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

*/



