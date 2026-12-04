/* Demo program - Pthread Mutex for synchronisation */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

/* Shared global variable — accessed by both threads
   WITHOUT mutex this would cause race condition
   Expected final value = 20000 (10000 + 10000) */
static int glob = 0;

/* Statically initialized mutex
   PTHREAD_MUTEX_INITIALIZER = simplest way to initialize
   no need to call pthread_mutex_init() */
static pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

static void *threadFunc1(void *arg)
{
    int loc, j, ret;
    int loops = 10000;

    printf("\n threadFunc1 Executed first\n");

    /* LOCK mutex before entering critical section
       if Thread2 already holds lock → Thread1 BLOCKS here
       waits until Thread2 unlocks ⏳ */
    ret = pthread_mutex_lock(&mtx);
    if (ret != 0)
        perror("pthread_mutex_lock");

    /* ── CRITICAL SECTION START ──
       only ONE thread executes this at a time
       Thread2 is blocked outside waiting 🔒

       Why loc instead of glob++ directly?
       loc = glob → read glob into local var
       loc++      → increment local var
       glob = loc → write back to glob
       This 3-step operation is NOT atomic without mutex
       mutex makes the entire loop atomic ✅ */
    for (j = 0; j < loops; j++) {
        loc = glob;   // step1: read
        loc++;        // step2: increment
        glob = loc;   // step3: write back
    }
    /* ── CRITICAL SECTION END ── */

    /* UNLOCK mutex — Thread2 can now proceed
       only owner (Thread1) can unlock 🔓 */
    ret = pthread_mutex_unlock(&mtx);
    if (ret != 0)
        perror("pthread_mutex_unlock");

    return NULL;
}

static void *threadFunc2(void *arg)
{
    int loc, j, ret;
    int loops = 10000;

    printf("\n threadFunc2 Executed first\n");

    /* LOCK mutex before entering critical section
       if Thread1 already holds lock → Thread2 BLOCKS here
       waits until Thread1 unlocks ⏳ */
    ret = pthread_mutex_lock(&mtx);
    if (ret != 0)
        perror("pthread_mutex_lock");

    /* ── CRITICAL SECTION START ──
       Thread1 is blocked outside waiting 🔒
       Thread2 safely increments glob 10000 times */
    for (j = 0; j < loops; j++) {
        loc = glob;   // step1: read
        loc++;        // step2: increment
        glob = loc;   // step3: write back
    }
    /* ── CRITICAL SECTION END ── */

    /* UNLOCK mutex — Thread1 can now proceed 🔓 */
    ret = pthread_mutex_unlock(&mtx);
    if (ret != 0)
        perror("pthread_mutex_unlock");

    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t t1, t2;
    int s;

    /* Create Thread1 — runs threadFunc1 */
    s = pthread_create(&t1, NULL, threadFunc1, NULL);
    if (s != 0)
        perror("pthread_create");

    /* Create Thread2 — runs threadFunc2
       both threads now running concurrently
       but mutex ensures only one runs critical section */
    s = pthread_create(&t2, NULL, threadFunc2, NULL);
    if (s != 0)
        perror("pthread_create");

#if 1
    /* pthread_join() — main blocks until t1 finishes
       ensures glob is fully updated before printing */
    s = pthread_join(t1, NULL);
    if (s != 0)
        perror("pthread_join");

    /* wait for t2 to finish as well */
    s = pthread_join(t2, NULL);
    if (s != 0)
        perror("pthread_join");
#endif

    /* Both threads done
       glob = 20000 always ✅ (mutex guaranteed no race condition)
       without mutex → random values like 10000~19999 ❌ */
    printf("glob = %d\n", glob);
    exit(0);
}

/* Output — glob is ALWAYS 20000 regardless of which thread runs first:

   threadFunc2 Executed first   ← scheduler picked Thread2 first
   threadFunc1 Executed first   ← Thread1 blocked, runs after Thread2 unlocks
   glob = 20000 ✅

   WHY ALWAYS 20000?
   ─────────────────
   With mutex:
   Thread2 locks → increments glob 0→10000 → unlocks
   Thread1 locks → increments glob 10000→20000 → unlocks
   Result = 20000 ✅ always correct

   WITHOUT mutex (remove lock/unlock to test):
   Thread1 reads glob=0, Thread2 reads glob=0 (same time!)
   Thread1 writes 1, Thread2 writes 1 (lost increment!)
   Result = random number < 20000 ❌ race condition
*/