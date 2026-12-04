/* Program to demonstrate wait and exit*/

#include<stdio.h> 
#include<stdlib.h> 
#include<sys/wait.h> 
#include<unistd.h> 
  
int main() 
{ 
    pid_t cpid; 
    int status = 0;
    cpid = fork();
    if(cpid == -1)
        exit(-1);           /* terminate child */

    if(cpid == 0){
        printf("\nchild executing first its pid = (%d)\n",getpid());
        sleep(20);
        printf("20 sec sleep over\n ");
        printf("Child pid = %d\n", getpid()); 
        exit(1);
    } 
    else{    
        printf("\n Parent executing before wait()\n");
       // cpid = wait(NULL); // if we don’t want to know exit status of child
        cpid = wait(&status); 
        printf("\n wait() in parent done\nParent pid = %d\n", getpid()); 
        printf("\n cpid returned is (%d)\n",cpid);
        printf("\n status is (%d)\n",status);
    }
  
    return 0; 
} 


#if 0
Process termination status (int) 16 bit number
1. status value if  child process has normal exit/termination
      MSB               LSB
   15......8    |     7......0
   XXXXXXXX     |     XXXXXXXX 
   exitStaus    |     0
   LSB are 0 is normal exit else it is upnormal exit
   MSB holds the exit status info in this case 1 which is 256 
   256 -->  0001 0000 0000
2. killed by signal
    15......8    |     7   ......0
    unused       |     X   termination signal
                       |
                       |-----> core dump flag

    got 9 --> 1001


#endif

/*
Ouput 1
=======
vboxuser@ubuntu:~/Desktop$ gcc wait_1.c -o wait_1
vboxuser@ubuntu:~/Desktop$ ./wait_1 

Parent executing before wait()

child executing first its pid = (8379)
20 sec sleep over
 Child pid = 8379

 wait() in parent done
Parent pid = 8378

 cpid returned is (8379)

 status is (256)
 */

 /*
 Output 2
 =========
 Terminal 1
 ==========
 vboxuser@ubuntu:~/Desktop$ gcc wait_1.c -o wait_1
vboxuser@ubuntu:~/Desktop$ ./wait_1 

 Parent executing before wait()

child executing first its pid = (8276)

 wait() in parent done
Parent pid = 8275

 cpid returned is (8276)

status is (9)
vboxuser@ubuntu:~/Desktop$ 

Terminal 2
==========
kill -9 8276
*/