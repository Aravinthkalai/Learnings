#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>


/* handler for SIGINT and SIGTERM */
static void signal_handler (int signo)
{
    if (signo == SIGTERM)
        printf ("Caught SIGTERM!\n");
    exit (EXIT_SUCCESS);
}


int main (void)
{
    printf("\n process ID is(%d)\n",getpid());
    /*Output 1 
     Default signal handler is specified whenever signal called
     it will execute default signal handler of SIGINT*/
    if (signal (SIGINT, SIG_DFL) == SIG_ERR) {
        fprintf (stderr, "Cannot ignore SIGHUP!\n");
        exit (EXIT_FAILURE);
    }
    /*Output 2
      For SIGTERM we have custom signal handler*/
    if (signal (SIGTERM, signal_handler) == SIG_ERR) {
        fprintf (stderr, "Cannot ignore SIGHUP!\n");
        exit (EXIT_FAILURE);
    }


    while(1);
    return 0;
}

/*Output 1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 3_sig.c -o 3_sig
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./3_sig 

 process ID is(3833)
^C
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

*/
/*output 2
Terminal 1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./3_sig 

 process ID is(3875)

Terminal 2
vboxuser@ubuntu:~/Desktop$ kill -15 3875
vboxuser@ubuntu:~/Desktop$ 

Terminal 1
Caught SIGTERM!
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/