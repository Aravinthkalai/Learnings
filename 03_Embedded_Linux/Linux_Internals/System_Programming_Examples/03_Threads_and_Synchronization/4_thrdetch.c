#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#define MAX 100

static void *threadFunc(void *arg)
{
    char *s = (char *) arg;
    int count = 0;
    printf("Thread: threadFunc started\n");

    pthread_detach(pthread_self());
    for(count = 0 ; count < MAX ; count ++);

    sleep(5);
    printf("\nThread: threadFunc exiting now\n");
}

int main(int argc, char *argv[])
{
    pthread_t t1_id;
    void *res;
    int s;

    s = pthread_create(&t1_id, NULL, threadFunc, NULL);
    if (s != 0)
        perror("pthread_create error");


    printf("Main Thread exiting now\n");
    pthread_exit(NULL);
}

/*Output 
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 4_thrdetch.c -lpthread -o 4_thrdetch
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./4_thrdetch | ts "%H:%M:%.S"
10:36:49.012927 Main Thread exiting now
10:36:49.013008 Thread: threadFunc started
10:36:54.005104 
10:36:54.005190 Thread: threadFunc exiting now
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/


