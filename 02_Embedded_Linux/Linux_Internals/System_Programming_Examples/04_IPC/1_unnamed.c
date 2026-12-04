/* Program to demonstrate unnamed semaphore
   Uses semaphore instead of mutex to protect shared variable glob
   compile: gcc 1_unnamed.c -lpthread -o 1_unnamed */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>

/* Shared global variable — accessed by all 3 threads
   without semaphore → race condition → wrong result ❌
   with semaphore    → always 30000  → correct result ✅ */
static int glob = 0;

/* Unnamed semaphore declared as GLOBAL
   so all threads can access it ✅
   unlike named semaphore, no filesystem entry
   lives in RAM only ✅ */
sem_t sem;

static void *threadFunc(void *arg)
{
    int loc, j, ret;
    int loops = 10000;

    printf("\nthreadFunc (%s) running\n", (char*)arg);

    /* sem_wait() — decrement semaphore
       if value > 0 → decrement and proceed immediately ✅
       if value = 0 → BLOCK ⏳ wait until another thread posts
       only ONE thread enters critical section at a time
       (because initial value = 1, like a mutex) */
    ret = sem_wait(&sem);
    printf("\nsemaphore acquired in (%s)\n", (char*)arg);
    if(ret != 0)
        perror("semaphore wait error");

    /* ── CRITICAL SECTION START ──
       only one thread runs here at a time
       other threads blocked at sem_wait() above ⏳

       3-step increment — NOT atomic without protection:
       step1: read glob into local
       step2: increment local
       step3: write back to glob */
    for(j = 0; j < loops; j++) {
        loc = glob;   // step1: read
        loc++;        // step2: increment
        glob = loc;   // step3: write back
    }
    /* ── CRITICAL SECTION END ── */

    /* sem_post() — increment semaphore
       "releases the ticket"
       next blocked thread unblocks and enters ✅ */
    ret = sem_post(&sem);
    if(ret != 0)
        perror("semaphore post error");

    printf("\nthreadFunc End for (%s)\n", (char*)arg);
    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t t1, t2, t3;
    int s;

    /* sem_init() MUST be called BEFORE pthread_create()
       BUG IN ORIGINAL CODE: sem_init() was after pthread_create() ❌
       threads could use semaphore before initialization → undefined behavior

       sem_init() arguments:
       &sem    = pointer to our global sem_t variable
       0       = pshared=0 → shared between THREADS (not processes)
                 if sharing between processes → use pshared=1
                 and place semaphore in shared memory
       1       = initial value = 1
                 means only 1 thread in critical section at a time
                 (like a mutex)
                 use value=2 to allow 2 threads simultaneously ✅ */
    if(sem_init(&sem, 0, 1) == -1) {
        perror("Error during sem_init");
        exit(1);
    }

    /* create 3 threads — all share same glob and same semaphore
       each thread will compete to enter critical section
       semaphore ensures only ONE at a time ✅ */
    s = pthread_create(&t1, NULL, threadFunc, "thr1");
    if(s != 0)
        perror("pthread_create");

    s = pthread_create(&t2, NULL, threadFunc, "thr2");
    if(s != 0)
        perror("pthread_create");

    s = pthread_create(&t3, NULL, threadFunc, "thr3");
    if(s != 0)
        perror("pthread_create");

    /* wait for all 3 threads to finish
       main blocks here until each thread completes ⏳ */
    s = pthread_join(t1, NULL);
    if(s != 0)
        perror("pthread_join");

    s = pthread_join(t2, NULL);
    if(s != 0)
        perror("pthread_join");

    s = pthread_join(t3, NULL);
    if(s != 0)
        perror("pthread_join");

    /* destroy semaphore — clean up
       only call when NO thread is waiting on it
       all threads finished → safe to destroy ✅
       unlike named semaphore, no filesystem entry to unlink */
    sem_destroy(&sem);

    /* glob should always be 30000 (3 threads × 10000 loops)
       semaphore guaranteed no race condition ✅
       without semaphore → random value < 30000 ❌ */
    printf("\nglob after all threads = %d\n", glob);
    exit(0);
}

/*
 * EXECUTION FLOW:
 * ───────────────
 * sem_init() → value = 1 (1 ticket)
 *
 * thr1 sem_wait() → value 1→0, enters ✅
 * thr2 sem_wait() → value=0, BLOCKS ⏳
 * thr3 sem_wait() → value=0, BLOCKS ⏳
 *
 * thr1 increments glob 0→10000
 * thr1 sem_post() → value 0→1
 * thr2 UNBLOCKS   → value 1→0, enters ✅
 *
 * thr2 increments glob 10000→20000
 * thr2 sem_post() → value 0→1
 * thr3 UNBLOCKS   → value 1→0, enters ✅
 *
 * thr3 increments glob 20000→30000
 * thr3 sem_post() → value 0→1
 *
 * glob = 30000 ✅ always correct
 *
 * SEMAPHORE vs MUTEX:
 * ────────────────────
 * Mutex      → only owner can unlock ⚠️
 * Semaphore  → any thread can post ✅ more flexible
 * Mutex      → value 0 or 1 only
 * Semaphore  → value can be N (allow N threads) ✅
 *
 * NAMED vs UNNAMED here:
 * ───────────────────────
 * Named   → /dev/shm/sem1 → for unrelated processes
 * Unnamed → RAM only      → for threads (pshared=0) ✅
 *           no filesystem entry, faster ✅

 Real Output
 =============
 vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 1_unnamed.c -lpthread -o 1_unnamed
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_unnamed 

threadFunc (thr1) running

semaphore acquired in (thr1)

threadFunc (thr3) running

threadFunc End for (thr1)

threadFunc (thr2) running

semaphore acquired in (thr3)

semaphore acquired in (thr2)

threadFunc End for (thr3)

threadFunc End for (thr2)

glob after all threads = 30000
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_unnamed 

threadFunc (thr1) running

semaphore acquired in (thr1)

threadFunc (thr2) running

threadFunc End for (thr1)

semaphore acquired in (thr2)

threadFunc (thr3) running

threadFunc End for (thr2)

semaphore acquired in (thr3)

threadFunc End for (thr3)

glob after all threads = 30000
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

 */