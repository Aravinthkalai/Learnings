#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>


/* handler for SIGINT and SIGTERM */
static void signal_handler (int signo)
{
    if (signo == SIGINT)
        printf ("Caught SIGINT!\n");
    else if (signo == SIGTERM)
        printf ("Caught SIGTERM!\n");
    exit (EXIT_SUCCESS);
}


int main (void)
{

    printf("\n process ID is(%d)\n",getpid());
    /*SIG_IGN will ignore the signal whenever SIGINT called*/
    if (signal (SIGINT, SIG_IGN) == SIG_ERR) {
        fprintf (stderr, "Cannot ignore SIGHUP!\n");
        exit (EXIT_FAILURE);
    }

    /*To send a signal to any process kill is used*/
     /* Output 2*/ 
  if (signal (SIGTERM, SIG_IGN) == SIG_ERR)
   /* Output 1*/
 //  if (signal (SIGTERM, signal_handler) == SIG_ERR) 
    {
        fprintf (stderr, "Cannot handle SIGTERM!\n");
        exit (EXIT_FAILURE);
    }
    while(1);
}

/*Output  1
Terminal 1
vboxuser@ubuntu:~/Desktop$ cd sys_prog_code/
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 2_sig.c -o 2_sig
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_sig 

process ID is(3087)

Terminal 2
vboxuser@ubuntu:~/Desktop$ kill -15 3087  --> sending signal to 
                                              process ID 3087 with 
                                              signal number as 15 which 
                                              is mapped to SIGTERM  
vboxuser@ubuntu:~/Desktop$ 

Terminal 1
Caught SIGTERM!
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/

/*Output 2
Terminal 1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 2_sig.c -o 2_sig
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_sig 

 process ID is(3272) --> 

Terminal 2
vboxuser@ubuntu:~/Desktop$ kill -15 3272
vboxuser@ubuntu:~/Desktop$ 

Note : To forcefully and immediately terminate use this command --> kill -9 processID
Terminal 2
vboxuser@ubuntu:~/Desktop$ kill -9 3487
vboxuser@ubuntu:~/Desktop$ 
Terminal 1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_sig 

 process ID is(3487)
Killed
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/

/*output 3
If we are not registering any callback then defaulr action will
occur let say commenting the code from 
this line if (signal (SIGINT, SIG_IGN) == SIG_ERR) 
to before this line      while(1); 
and if we press ctrl+c then it will automatically execute the
default signal handler

vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 2_sig.c -o 2_sig
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_sig 

 process ID is(3618)
^C
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/
/*Output 4
No we used SIGTERM signal termination the the dafault handler
of signal terminator is called
Terminal 1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_sig 

 process ID is(3659)

Terminal 2
vboxuser@ubuntu:~/Desktop$ kill -15 3659

Terminal 1
Terminated

vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/