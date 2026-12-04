#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* ── Thread function ──
   This is the function that Thread 1 will execute
   'arg' is the argument passed from pthread_create() */
static void *threadFunc(void *arg)
{
    /* Cast void* back to char* to use as string
       arg = "Hello world" passed from main */
    char *str = (char *) arg;

    /* Both main thread and this thread have SAME PID
       confirms they are inside same process */
    printf("ThreadFunc: arguments passed to thread are: %s , pid = (%d)\n", str, getpid());

    /* Thread sleeps 2 seconds, meanwhile main thread continues running
       shows concurrent execution */
    (void)sleep(2);

    printf("\nthreadFunc: exiting now\n");

    /* return(0) = thread exits normally
       same as pthread_exit(0) here
       only THIS thread exits, process continues */
    return(0);
}

int main(int argc, char *argv[])
{
    pthread_t t1;   // stores Thread 1's ID
    void *res;      // to store return value from thread (not used here)
    int s;          // stores pthread_create return value (0=success)

    /* Create Thread 1:
       &t1          → store thread ID here
       NULL         → default thread attributes
       threadFunc   → function thread will execute
       "Hello world"→ argument passed to threadFunc */
    s = pthread_create(&t1, NULL, threadFunc, "Hello world");

    /* pthread_create returns 0 on success
       positive number on error (NOT -1 like normal syscalls) */
    if (s != 0)
        perror("Thread create error");

        /* if you want to wait until thread 1 finishes it work use
        pthrad_join()
        printf("main: thread created, now waiting for it to finish\n");
        s = pthread_join(t1, &res);
        /* pthread_join() — main thread BLOCKS here
        waits for t1 to finish completely
        similar to wait() for processes
        &t1  → which thread to wait for
        &res → collect return value from thread 
        s = pthread_join(t1, &res);
        if(s != 0)
            perror("Thread join error");

    */

    /* Main thread continues immediately after pthread_create()
       doesn't wait for Thread 1
       both main and Thread 1 run concurrently from here
       same PID confirms same process */
    printf("main thread: Message from main() , pid = (%d)\n", getpid());

    /* Main thread sleeps 5 seconds
       Thread 1 sleeps only 2 seconds
       so Thread 1 finishes first (at t=2sec)
       main thread finishes later (at t=5sec) */
    sleep(5);

    printf("\nmain thread: exiting now\n");

    /* exit(0) = entire process exits
       kills all remaining threads*/
    exit(0);
}

/*Output 
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_thread_create 
main thread: Message from main() , pid = (6858)
ThreadFunc: arguments passed to thread are: Hello world , pid = (6858)

threadFunc: exiting now

main thread: exiting now
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/