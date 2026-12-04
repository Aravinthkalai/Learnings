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

    while(1){
        sleep(1);
        printf("\nthreadFunc: executing loop\n");
    }

    sleep(5);
    printf("\nThread: threadFunc exiting now\n");
}

int main(int argc, char *argv[])
{
    pthread_t t1_id;
    void *res;
    int s, count;

    printf("\nMain thread started:\n");
    s = pthread_create(&t1_id, NULL, threadFunc, NULL);
    if (s != 0)
        perror("pthread_create error");

    for(count = 0 ; count < 3 ; count ++){
        sleep(2);
        printf("\n    Main thread: count value = (%d)\n",count);
    }
    pthread_cancel(t1_id);

    printf("Main Thread exiting now\n");
    pthread_exit(NULL);
}

/*Output 
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 5_thrcancel.c -lpthread -o 5_thrcancel
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./5_thrcancel | ts "%H:%M:%.S"
10:41:46.597102 
10:41:46.597146 Main thread started:
10:41:46.597151 Thread: threadFunc started
10:41:47.586949 
10:41:47.586997 threadFunc: executing loop
10:41:48.588082 
10:41:48.588169 threadFunc: executing loop
10:41:48.589988 
10:41:48.590066     Main thread: count value = (0)
10:41:49.588201 
10:41:49.588266 threadFunc: executing loop
10:41:50.588751 
10:41:50.588844 threadFunc: executing loop
10:41:50.590766 
10:41:50.590852     Main thread: count value = (1)
10:41:51.589930 
10:41:51.590022 threadFunc: executing loop
10:41:52.590497 
10:41:52.590562 threadFunc: executing loop
10:41:52.591595 
10:41:52.591628     Main thread: count value = (2)
10:41:52.591633 Main Thread exiting now
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/


