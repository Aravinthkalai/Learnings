/* Demo program - Pthread Mutex trylock() with retry
   Modified from single threadFunc version
   Added retry loop — thread keeps trying until it gets lock ✅ */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

/* Shared global variable */
static int glob = 0;

/* Statically initialized mutex */
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

/* Single threadFunc used by both threads
   with trylock() + retry loop
   keeps retrying until lock is acquired ✅ */
static void *threadFunc(void *arg)
{
    int loc, j, ret;
    int loops   = 10000;
    int retries = 0;  // count how many times we retried

    printf("\nThread %ld: trying to get lock\n", pthread_self());

    /* RETRY LOOP — keep trying until lock acquired
       this combines trylock() reliability with lock() persistence
       but without blocking forever ✅ */
    while(1) {
        ret = pthread_mutex_trylock(&mtx);

        if(ret == 0) {
            /* got the lock ✅ */
            printf("\nThread %ld: got lock after %d retries\n",
                    pthread_self(), retries);
            break;  // exit retry loop, proceed to critical section

        } else {
            /* mutex busy — back off and retry
               small sleep avoids busy waiting (CPU spinning) ✅ */
            retries++;
            printf("\nThread %ld: mutex BUSY, retry #%d\n",
                    pthread_self(), retries);
            usleep(100);  // sleep 100 microseconds before retry
        }
    }

    /* ── CRITICAL SECTION START ──
       reached here only after successfully getting lock
       other thread blocked in retry loop above ⏳ */
    for(j = 0; j < loops; j++) {
        loc = glob;    // step1: read
        loc++;         // step2: increment
        glob = loc;    // step3: write back
    }
    /* ── CRITICAL SECTION END ── */

    printf("\nThread %ld: done, releasing lock\n", pthread_self());

    /* unlock — waiting thread can now get lock 🔓 */
    pthread_mutex_unlock(&mtx);

    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t t1, t2;
    int s;

    /* Both threads use same threadFunc
       both will retry until they get lock ✅
       guarantees both threads complete their work
       glob will always be 20000 ✅ */
    s = pthread_create(&t1, NULL, threadFunc, NULL);
    if(s != 0)
        perror("pthread_create");

    s = pthread_create(&t2, NULL, threadFunc, NULL);
    if(s != 0)
        perror("pthread_create");

    /* wait for both threads */
    s = pthread_join(t1, NULL);
    if(s != 0)
        perror("pthread_join");

    s = pthread_join(t2, NULL);
    if(s != 0)
        perror("pthread_join");

    /* always 20000 because retry loop ensures
       both threads complete their work ✅ */
    printf("\nfinal glob = %d\n", glob);
    exit(0);
}

/* Expected Output:
   Thread 1: trying to get lock
   Thread 2: trying to get lock
   Thread 1: got lock after 0 retries     ← Thread1 got it first
   Thread 2: mutex BUSY, retry #1         ← Thread2 retrying
   Thread 2: mutex BUSY, retry #2
   Thread 1: done, releasing lock
   Thread 2: got lock after 2 retries     ← Thread2 gets it now ✅
   Thread 2: done, releasing lock
   final glob = 20000 ✅                  ← both completed work

   KEY DIFFERENCE BETWEEN TWO PROGRAMS:
   ──────────────────────────────────────
   Program1 (no retry) → one thread skips → glob = 10000 ⚠️
   Program2 (retry)    → both complete    → glob = 20000 ✅
   trylock() + retry   → best of both worlds, no blocking forever ✅ 

   Real Output :
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./5_mut | ts "%H:%M:%.S"
13:15:39.196427 
13:15:39.196481 Thread 129691925083840: trying to get lock
13:15:39.196487 
13:15:39.196491 Thread 129691925083840: got lock after 0 retries
13:15:39.196518 
13:15:39.196521 Thread 129691925083840: done, releasing lock
13:15:39.196525 
13:15:39.196529 Thread 129691916691136: trying to get lock
13:15:39.196532 
13:15:39.196536 Thread 129691916691136: got lock after 0 retries
13:15:39.196539 
13:15:39.196543 Thread 129691916691136: done, releasing lock
13:15:39.196547 
13:15:39.196550 final glob = 20000
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

*/