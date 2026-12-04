/* Demo program - Pthread Mutex
   KEY DIFFERENCE from previous program:
   Both threads use SAME threadFunc instead of separate functions
   This is cleaner and more practical approach ✅ */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

/* Shared global variable — accessed by both threads
   Without mutex → race condition → wrong result ❌
   With mutex    → always 20000  → correct result ✅ */
static int glob = 0;

/* Statically initialized mutex — shared between both threads
   same mutex used by both threads to protect glob */
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

/* Single threadFunc used by BOTH threads
   previous example had threadFunc1 and threadFunc2 separately
   this approach is cleaner — same logic, reused by both ✅
   'arg' is NULL here, not used */
static void *threadFunc(void *arg)
{
    int loc, j, ret;
    int loops = 10000;

    /* LOCK mutex before critical section
       Thread1 calls this → locks 🔒
       Thread2 calls this → BLOCKS and waits ⏳
       (or vice versa depending on scheduler) */
    ret = pthread_mutex_lock(&mtx);
    if (ret != 0)
        perror("pthread_mutex_lock");

    /* ── CRITICAL SECTION START ──
       only one thread executes this at a time
       other thread blocked at pthread_mutex_lock() above

       3-step increment is NOT atomic without mutex:
       step1: read glob into local variable
       step2: increment local variable
       step3: write back to glob
       mutex makes entire loop atomic ✅ */
    for (j = 0; j < loops; j++) {
        loc = glob;    // step1: read
        loc++;         // step2: increment
        glob = loc;    // step3: write back
    }
    /* ── CRITICAL SECTION END ── */

    /* UNLOCK mutex — waiting thread can now proceed 🔓
       only owner thread can unlock */
    ret = pthread_mutex_unlock(&mtx);
    if (ret != 0)
        perror("pthread_mutex_unlock");

    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t t1, t2;
    int s;

    /* Create Thread1 — runs threadFunc
       t1 and t2 both point to SAME function
       this is the key difference from previous example ✅ */
    s = pthread_create(&t1, NULL, threadFunc, NULL);
    if (s != 0)
        perror("pthread_create");

    /* Create Thread2 — also runs same threadFunc
       both threads now running concurrently
       competing for same mutex to access glob */
    s = pthread_create(&t2, NULL, threadFunc, NULL);
    if (s != 0)
        perror("pthread_create");

    /* Wait for Thread1 to finish completely
       main blocks here ⏳ */
    s = pthread_join(t1, NULL);
    if (s != 0)
        perror("pthread_join");

    /* Wait for Thread2 to finish completely
       main blocks here ⏳ */
    s = pthread_join(t2, NULL);
    if (s != 0)
        perror("pthread_join");

    /* Both threads done, print final value
       always 20000 because mutex protected glob ✅ */
    printf("glob = %d\n", glob);
    exit(0);
}

/* Output — always 20000 ✅

   HOW EXECUTION FLOWS:
   ────────────────────
   t=0: Thread1 & Thread2 both created, run concurrently

   CASE 1: Thread1 gets mutex first
   Thread1 locks 🔒 → increments glob 0→10000 → unlocks 🔓
   Thread2 was blocked ⏳ → now locks 🔒 → increments 10000→20000 → unlocks 🔓
   glob = 20000 ✅

   CASE 2: Thread2 gets mutex first
   Thread2 locks 🔒 → increments glob 0→10000 → unlocks 🔓
   Thread1 was blocked ⏳ → now locks 🔒 → increments 10000→20000 → unlocks 🔓
   glob = 20000 ✅

   BOTH CASES = 20000 always ✅
   Order doesn't matter — mutex guarantees correct result

   DIFFERENCE FROM PREVIOUS EXAMPLE:
   ───────────────────────────────────
   Previous → threadFunc1 and threadFunc2 (two separate functions)
   This     → single threadFunc reused by both threads (cleaner ✅)
   Result   → same in both cases = 20000
*/