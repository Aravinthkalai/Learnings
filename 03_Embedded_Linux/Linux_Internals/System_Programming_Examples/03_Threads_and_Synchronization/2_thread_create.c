#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


static void * threadFunc(void *arg)
{
    char *s = (char *) arg;
    printf("ThreadFunc: %s , printed in threadFunc pid = (%d)\n", s,getpid());
    (void)sleep(15);
    printf("\nthreadFunc: exiting now\n");
    pthread_exit(0);
}

int main(int argc, char *argv[])
{
    pthread_t t1;
    void *res;
    int s;

    s = pthread_create(&t1, NULL, threadFunc, "Hello world");
    if (s != 0)
        perror("Thread create error");
    printf("main thread: Message from main() , pid = (%d)\n",getpid());

    sleep(5);
    printf("\nmain thread: after sleep 5 sec\n");

    /* Even though the thread is running, since the main thread exits here,
    every thread created by this main thread will also exit immediately. */
    exit(0); 
    /* Here we only exit the main thread, not the other threads created by it,
    so threadFunc will exit after 15 seconds. */
    //pthread_exit(0);
}

/*Output  --> pthread_exit(0);
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./2_thread_create | ts "%H:%M:%.S"
08:46:46.515310 main thread: Message from main() , pid = (6626)
08:46:46.515352 ThreadFunc: Hello world , printed in threadFunc pid = (6626)
08:46:51.514511 
08:46:51.514577 main thread: after sleep 5 sec
08:47:01.520764 
08:47:01.520873 threadFunc: exiting now
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/
/*output  exit(0); 
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./2_thread_create | ts "%H:%M:%.S"
08:47:47.371517 main thread: Message from main() , pid = (6776)
08:47:47.371559 ThreadFunc: Hello world , printed in threadFunc pid = (6776)
08:47:52.357880 
08:47:52.357939 main thread: after sleep 5 sec
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/
