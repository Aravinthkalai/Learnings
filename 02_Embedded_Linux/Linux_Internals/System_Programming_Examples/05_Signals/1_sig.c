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
/*If the exit fun is remvoed then whenever we press ctrl + c 
it never exit the process best practices is to don't change the
default behavioir*/
   // exit (EXIT_SUCCESS); 
}


int main (void)
{
    printf("\n process ID is(%d)\n",getpid());
    /*whenever the ctrl + c is pressed SIGINT will be executed
    Registering callback for SIGINT*/
    if (signal (SIGINT, signal_handler) == SIG_ERR) {
        fprintf (stderr, "Cannot handle SIGHUP!\n");
        exit (-1);
    }

    if (signal (SIGTERM, signal_handler) == SIG_ERR) {
        fprintf (stderr, "Cannot handle SIGTERM!\n");
        exit (-1);
    }
    while(1);
}

/*Output 1 
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 1_sig.c -o 1_sig
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_sig 

 process ID is(2504)
^CCaught SIGINT!
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/

/*Output 2 if we remove exit() in signal handler
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 1_sig.c -o 1_sig
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_sig 

 process ID is(2723)
^CCaught SIGINT!
^CCaught SIGINT!

*/