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
    for(count = 0 ; count < MAX ; count ++);

    sleep(5);
    printf("\nThread: threadFunc exiting now\n");
    if ( count < 500){
       return (void *) " count < 500";
    }else {
       return (void *) "count > 500";
    }
}

int main(int argc, char *argv[])
{
    pthread_t t1_id;
    void *res;
    int s;

    s = pthread_create(&t1_id, NULL, threadFunc, NULL);
    if (s != 0)
        perror("pthread_create error");


#if 0
    /*main thread wait until the current thread finishes its
    executin like waitpid()*/
    s = pthread_join(t1_id, &res);
    if (s != 0)
        perror("pthread_join error");
    printf("main thread: Thread returned %s\n",(char *) res);
#endif

    printf("Main Thread exiting now\n");
    pthread_exit(NULL);
}

/*Output #if 1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./3_thrjoin | ts "%H:%M:%.S"
10:06:13.273212 Thread: threadFunc started
10:06:18.259821 
10:06:18.259905 Thread: threadFunc exiting now
10:06:18.259919 main thread: Thread returned  count < 500
10:06:18.259928 Main Thread exiting now
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/

/*output 2 $if 0
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./3_thrjoin | ts "%H:%M:%.S"
10:08:14.772300 Main Thread exiting now
10:08:14.772357 Thread: threadFunc started
10:08:19.764342 
10:08:19.764449 Thread: threadFunc exiting now
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/