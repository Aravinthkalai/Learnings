#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

/* Mutex protects shared variables: doneFlag and buf
   Condition variable signals state change between threads */
pthread_mutex_t my_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  myConVar = PTHREAD_COND_INITIALIZER;

int  doneFlag = 0;   /* shared state: 0 = not done, 1 = producer done */
char buf[100];       /* shared buffer: producer writes, consumer reads  */

/* ── PRODUCER THREAD ──────────────────────────────────────────
   Produces data into buf, sets doneFlag=1, signals consumer. */
void *threadA(void *p)
{
    printf("\nthreadA Scheduled\n");

    sleep(1); /* simulate some work before producing */

    pthread_mutex_lock(&my_mutex);  /* lock before touching shared variables */

    printf("\nthreadA: producing data...\n");

    /* produce data into shared buffer */
    sprintf(buf, "This is data Buffer");
    doneFlag = 1;  /* mark production complete BEFORE signalling */

    /* signal — wakes up ONE thread waiting on myConVar
       threadB is sleeping in pthread_cond_wait() → it wakes up now */
    pthread_cond_signal(&myConVar);

    pthread_mutex_unlock(&my_mutex); /* unlock so consumer can re-acquire mutex */

    return NULL;
}

/* ── CONSUMER THREAD ──────────────────────────────────────────
   Waits until producer signals, then consumes the data. */
void *threadB(void *p)
{
    printf("\nthreadB Scheduled\n");

    pthread_mutex_lock(&my_mutex);  /* lock before checking shared variable */

    /* WHILE not if — guards against spurious wakeups.
       Spurious wakeup: pthread_cond_wait() returns even without a signal.
       POSIX allows this. while re-checks doneFlag and sleeps again if needed.
       if would blindly proceed even on a spurious wakeup → bug */
    while (doneFlag == 0) {
        /* pthread_cond_wait does 3 things:
           1. atomically unlocks my_mutex   ← allows producer to lock and signal
           2. sleeps waiting for signal     ← threadB blocks here
           3. re-locks my_mutex on wakeup  ← safe to read shared vars again */
        pthread_cond_wait(&myConVar, &my_mutex);
    }

    /* only reaches here when doneFlag == 1 (producer is done) */
    printf("\nthreadB: signal received, doneFlag = %d\n", doneFlag);
    printf("threadB: buffer received from producer = (%s)\n", buf);

    pthread_mutex_unlock(&my_mutex);

    return NULL;
}

int main(int argc, char **argv)
{
    pthread_t pthreadA, pthreadB;

    /* create both threads — scheduler decides who runs first
       but condition variable ensures correct execution order */
    pthread_create(&pthreadA, NULL, threadA, NULL);
    pthread_create(&pthreadB, NULL, threadB, NULL);

    /* main blocks until both threads finish */
    pthread_join(pthreadA, NULL);
    pthread_join(pthreadB, NULL);

    printf("\nMain thread exiting\n");
    return EXIT_SUCCESS;
}

/* OUTPUT — threadA critical section ALWAYS executes before threadB
   regardless of which thread the scheduler picks first:

   threadA Scheduled
   threadB Scheduled
   threadA: producing data...
   threadB: signal received, doneFlag = 1
   threadB: buffer received from producer = (This is data Buffer)
   Main thread exiting

Why doneFlag is required?
   What if threadA runs and signals BEFORE threadB even calls pthread_cond_wait()?
    threadA: locks mutex
    threadA: writes buf
    threadA: doneFlag = 1
    threadA: pthread_cond_signal()   ← signal sent, but nobody is waiting yet!
    threadA: unlocks mutex

    threadB: locks mutex
    threadB: pthread_cond_wait()     ← now waits... FOREVER ❌
                                        signal already fired and is GONE
                                        no one will signal again

*/