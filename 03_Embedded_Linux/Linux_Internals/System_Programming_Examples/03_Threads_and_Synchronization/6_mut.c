/* Demo program - pthread_mutex_timedlock() for synchronisation
   Based on the mutex lock/unlock demo, extended to show TIMED locking.


   SCENARIO IN THIS DEMO:
   ──────────────────────
   Thread1 holds the mutex for 4 seconds (simulating slow work).
   Thread2 tries to acquire it but gives up after 2 seconds → TIMEOUT.
   Thread3 tries to acquire it but waits long enough (6 sec) → SUCCEEDS.

   Expected output:
     Thread1: Lock acquired — starting slow work (sleeping 4s)...
     Thread2: Timed out! Could not acquire lock within 2 seconds.
     Thread1: Work done. Releasing lock.
     Thread3: Lock acquired after waiting.
     Thread3: glob = 10000
     Final glob = 20000
*/

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>       /* clock_gettime(), struct timespec */
#include <errno.h>      /* ETIMEDOUT */
#include <unistd.h>     /* sleep(), usleep() */

/* Shared global variable */
static int glob = 0;

/* Statically initialized mutex */
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

/* ─────────────────────────────────────────────────────────────
   HELPER: build an absolute deadline N seconds from right now.

   pthread_mutex_timedlock() needs ABSOLUTE wall-clock time,
   NOT a relative "wait N seconds" duration.

   So we: read current time → add N seconds → pass as deadline.
   ───────────────────────────────────────────────────────────── */
static struct timespec make_deadline(int seconds_from_now)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts); /* get current wall-clock time */
    ts.tv_sec += seconds_from_now;      /* push N seconds into the future */
    return ts;
}

/* ─────────────────────────────────────────────────────────────
   THREAD 1 — Acquires mutex normally and holds it for 4 seconds.
              This forces Thread2 to time out (Thread2 waits only 2s).
              Thread3 survives because it waits up to 6s.
   ───────────────────────────────────────────────────────────── */
static void *threadFunc1(void *arg)
{
    int ret = pthread_mutex_lock(&mtx);
    if (ret != 0) { perror("Thread1 lock"); return NULL; }

    printf("\n Thread1: Lock acquired — starting slow work (sleeping 4s)...\n");

    /* Simulate slow work — holds lock for 4 seconds.
       Thread2 deadline = 2s → will TIMEOUT.
       Thread3 deadline = 6s → will SUCCEED after this sleep. */
    sleep(4);

    /* ── CRITICAL SECTION ── */
    for (int j = 0; j < 10000; j++) {
        int loc = glob;
        loc++;
        glob = loc;
    }

    printf(" Thread1: Work done. Releasing lock.\n");
    pthread_mutex_unlock(&mtx);
    return NULL;
}

/* ─────────────────────────────────────────────────────────────
   THREAD 2 — Uses timedlock with a 2s deadline.
              Thread1 holds lock for 4s → Thread2 TIMES OUT.

   Return values of pthread_mutex_timedlock():
     0         → lock acquired ✅
     ETIMEDOUT → deadline passed, lock not acquired ⏰
     other     → real error ❌
   ───────────────────────────────────────────────────────────── */
static void *threadFunc2(void *arg)
{
    struct timespec deadline = make_deadline(2); /* give up after 2s */

    printf("\n Thread2: Trying to acquire lock (timeout in 2s)...\n");

    /* KEY CALL — will not wait beyond the deadline */
    int ret = pthread_mutex_timedlock(&mtx, &deadline);

    if (ret == ETIMEDOUT) {
        /* graceful timeout — no lock acquired, no crash, no infinite wait */
        printf(" Thread2: Timed out! Lock not acquired within 2 seconds.\n");
        printf(" Thread2: Skipping work — glob unchanged by Thread2.\n");
        return NULL;
    }

    if (ret != 0) { perror("Thread2 timedlock"); return NULL; }

    /* ── CRITICAL SECTION (only if lock was acquired in time) ── */
    printf(" Thread2: Lock acquired! Incrementing glob.\n");
    for (int j = 0; j < 10000; j++) {
        int loc = glob; loc++; glob = loc;
    }
    pthread_mutex_unlock(&mtx);
    return NULL;
}

/* ─────────────────────────────────────────────────────────────
   THREAD 3 — Uses timedlock with a 6s deadline.
              Thread1 holds lock for 4s → Thread3 waits and SUCCEEDS.
              Shows that timedlock works fine when lock frees before deadline.
   ───────────────────────────────────────────────────────────── */
static void *threadFunc3(void *arg)
{
    struct timespec deadline = make_deadline(6); /* generous — outlasts Thread1 */

    printf("\n Thread3: Trying to acquire lock (timeout in 6s)...\n");

    int ret = pthread_mutex_timedlock(&mtx, &deadline);

    if (ret == ETIMEDOUT) {
        printf(" Thread3: Timed out unexpectedly!\n");
        return NULL;
    }

    if (ret != 0) { perror("Thread3 timedlock"); return NULL; }

    /* ── CRITICAL SECTION ── */
    printf(" Thread3: Lock acquired after waiting. Incrementing glob.\n");
    for (int j = 0; j < 10000; j++) {
        int loc = glob; loc++; glob = loc;
    }
    printf(" Thread3: glob = %d after Thread3's increment.\n", glob);

    pthread_mutex_unlock(&mtx);
    return NULL;
}

/* ─────────────────────────────────────────────────────────────
   MAIN
   ───────────────────────────────────────────────────────────── */
int main(void)
{
    pthread_t t1, t2, t3;
    int s;

    /* Thread1 first — grabs the lock immediately */
    s = pthread_create(&t1, NULL, threadFunc1, NULL);
    if (s != 0) { perror("pthread_create t1"); exit(1); }

    /* Small delay so Thread1 is inside the lock before Thread2/3 try */
    usleep(100000); /* 100ms */

    s = pthread_create(&t2, NULL, threadFunc2, NULL);
    if (s != 0) { perror("pthread_create t2"); exit(1); }

    s = pthread_create(&t3, NULL, threadFunc3, NULL);
    if (s != 0) { perror("pthread_create t3"); exit(1); }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    /* Thread1: +10000, Thread2: timed out +0, Thread3: +10000 → 20000 */
    printf("\n Final glob = %d\n", glob);
    printf(" (Thread1: +10000  |  Thread2: timed out +0  |  Thread3: +10000)\n\n");

    exit(0);
}

/*
   WHEN TO REACH FOR timedlock():
   ✅ Servers / UIs that must stay responsive
   ✅ Watchdog threads detecting deadlocks
   ✅ Retry loops with back-off strategy
   ✅ Any place "give up gracefully" beats waiting forever

Real output
=============
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 6_mut.c -lpthread -o 6_mut
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./6_mut | ts "%H:%M:%.S"
13:30:57.832154 
13:30:57.832271  Thread1: Lock acquired — starting slow work (sleeping 4s)...
13:30:57.918473 
13:30:57.918546  Thread2: Trying to acquire lock (timeout in 2s)...
13:30:57.918557 
13:30:57.918565  Thread3: Trying to acquire lock (timeout in 6s)...
13:30:59.922508  Thread2: Timed out! Lock not acquired within 2 seconds.
13:30:59.922713  Thread2: Skipping work — glob unchanged by Thread2.
13:31:01.818307  Thread1: Work done. Releasing lock.
13:31:01.818370  Thread3: Lock acquired after waiting. Incrementing glob.
13:31:01.818376  Thread3: glob = 20000 after Thread3's increment.
13:31:01.818379 
13:31:01.818383  Final glob = 20000
13:31:01.818387  (Thread1: +10000  |  Thread2: timed out +0  |  Thread3: +10000)
13:31:01.818390 
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/