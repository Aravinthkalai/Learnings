/* Demo program - Pthread Mutex trylock()
   Modified from two threadFunc version */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* Shared global variable */
static int glob = 0;

/* Statically initialized mutex */
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

static void *threadFunc1(void *arg)
{
    int loc, j, ret;
    int loops = 10000;

    printf("\nthreadFunc1 trying to get lock\n");

    /* trylock() — NON BLOCKING attempt to lock
       if mutex is UNLOCKED → locks immediately, returns 0 ✅
       if mutex is LOCKED   → returns EBUSY immediately, doesn't block ❌
       unlike lock() which blocks and waits forever */
    ret = pthread_mutex_trylock(&mtx);
    if(ret == 0) {
        /* got the lock successfully ✅ */
        printf("\nthreadFunc1: got the lock, entering critical section\n");

        /* ── CRITICAL SECTION START ── */
        for(j = 0; j < loops; j++) {
            loc = glob;   // step1: read
            loc++;        // step2: increment
            glob = loc;   // step3: write back
        }
        /* ── CRITICAL SECTION END ── */

        printf("\nthreadFunc1: done, releasing lock\n");
        pthread_mutex_unlock(&mtx);  // unlock 🔓

    } else {
        /* couldn't get lock — mutex already taken by Thread2
           instead of waiting, Thread1 backs off ✅
           this avoids deadlock and blocking forever */
        printf("\nthreadFunc1: mutex BUSY! could not get lock, skipping\n");
        printf("\nthreadFunc1: glob value as of now = %d\n", glob);
    }

    return NULL;
}

static void *threadFunc2(void *arg)
{
    int loc, j, ret;
    int loops = 10000;

    printf("\nthreadFunc2 trying to get lock\n");

    /* trylock() — same non blocking attempt
       if Thread1 already locked → returns EBUSY immediately */
    ret = pthread_mutex_trylock(&mtx);
    if(ret == 0) {
        /* got the lock successfully ✅ */
        printf("\nthreadFunc2: got the lock, entering critical section\n");

        /* ── CRITICAL SECTION START ── */
        for(j = 0; j < loops; j++) {
            loc = glob;   // step1: read
            loc++;        // step2: increment
            glob = loc;   // step3: write back
        }
        /* ── CRITICAL SECTION END ── */

        printf("\nthreadFunc2: done, releasing lock\n");
        pthread_mutex_unlock(&mtx);  // unlock 🔓

    } else {
        /* couldn't get lock — mutex already taken by Thread1
           Thread2 backs off immediately instead of blocking ✅ */
        printf("\nthreadFunc2: mutex BUSY! could not get lock, skipping\n");
        printf("\nthreadFunc2: glob value as of now = %d\n", glob);
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t t1, t2;
    int s;

    /* Create both threads — both will compete for mutex
       using trylock() — loser backs off immediately
       instead of blocking forever */
    s = pthread_create(&t1, NULL, threadFunc1, NULL);
    if(s != 0)
        perror("pthread_create");

    s = pthread_create(&t2, NULL, threadFunc2, NULL);
    if(s != 0)
        perror("pthread_create");

    /* wait for both threads to finish */
    s = pthread_join(t1, NULL);
    if(s != 0)
        perror("pthread_join");

    s = pthread_join(t2, NULL);
    if(s != 0)
        perror("pthread_join");

    /* glob may be 10000 or 20000 depending on who got lock
       if both got lock sequentially → 20000 ✅
       if one backed off            → 10000 ⚠️
       this is expected behavior of trylock() */
    printf("\nfinal glob = %d\n", glob);
    exit(0);
}

/* Expected Output:
   threadFunc2 trying to get lock
   threadFunc1 trying to get lock
   threadFunc2: got the lock, entering critical section   ← Thread2 won
   threadFunc1: mutex BUSY! could not get lock, skipping  ← Thread1 backed off
   threadFunc1: glob value as of now = 0
   threadFunc2: done, releasing lock
   final glob = 10000  ← only Thread2 incremented ⚠️

   NOTE: glob = 10000 not 20000 because Thread1 backed off
   This is the tradeoff of trylock() — fast but may skip work ⚠️ 
   
** Real Output **
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./4_mut | ts "%H:%M:%.S"
13:16:08.677426 
13:16:08.677468 threadFunc1 trying to get lock
13:16:08.677473 
13:16:08.677477 threadFunc1: got the lock, entering critical section
13:16:08.677480 
13:16:08.677484 threadFunc2 trying to get lock
13:16:08.677487 
13:16:08.677490 threadFunc2: mutex BUSY! could not get lock, skipping
13:16:08.677494 
13:16:08.677497 threadFunc2: glob value as of now = 8095
13:16:08.677501 
13:16:08.677504 threadFunc1: done, releasing lock
13:16:08.677507 
13:16:08.677510 final glob = 10000
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

   */