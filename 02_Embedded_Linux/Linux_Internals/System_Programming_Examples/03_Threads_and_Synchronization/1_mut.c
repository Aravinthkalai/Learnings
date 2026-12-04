/* incorrect method of accessing global variable*/

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static int glob = 0;

static void *threadFunc1(void *arg)
{
    int loc, j;
    int loop = 10000;
    for (j = 0; j < loop; j++) {
        loc = glob;
        loc++;
        glob = loc;
        }
    return NULL;
}

static void *threadFunc2(void *arg)
{
    int loop = 10000;
    int loc, j;
    for (j = 0; j < loop; j++) {
        loc = glob;
        loc++;
        glob = loc;
        }
    return NULL;
}


int main(int argc, char *argv[])
{
    pthread_t t1, t2;
    int loops, s;
    s = pthread_create(&t1, NULL, threadFunc1, NULL);
    if (s != 0)
        perror("pthread_create");
    s = pthread_create(&t2, NULL, threadFunc2, NULL);
    if (s != 0)
        perror("pthread_create");
    s = pthread_join(t1, NULL);
    if (s != 0)
        perror("pthread_join");
    s = pthread_join(t2, NULL);
    if (s != 0)
        perror("pthread_join");
    printf("glob = %d\n", glob);
    exit(0);
}

/*
Output 
Every time we execute the code, we should get 20000, but the output is different, 
which indicates that the two threads are not synchronized.

vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 1_mut.c -lpthread -o 1_mut
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./1_mut | ts "%H:%M:%.S"
11:01:07.494098 glob = 20000
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./1_mut | ts "%H:%M:%.S"
11:01:12.799585 glob = 18013
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./1_mut | ts "%H:%M:%.S"
11:01:14.819435 glob = 20000
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./1_mut | ts "%H:%M:%.S"
11:01:15.607604 glob = 16404
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/