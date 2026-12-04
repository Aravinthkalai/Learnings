/* Named Semaphore - Process 3
   Opens existing semaphore
   Will BLOCK if value = 0 (both Process 1 and 2 inside)
   compile: gcc 3_sem.c -lpthread -o 3_sem
   run in Terminal 3 */

#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <unistd.h>

int main()
{
    int ret, sval;
    unsigned int value;
    sem_t *sem;

    /* open existing semaphore — same name "/sem1"
       semaphore created by Process 1
       visible at /dev/shm/sem1 ✅ */
    sem = sem_open("/sem1", O_RDWR);
    if(sem == SEM_FAILED) {
        perror("sem_open fail");
        return -1;
    } else {
        printf("\nsem_open success\n");
    }

    /* get current value
       if Process1 and Process2 both ran sem_wait():
       value = 0 (both tickets taken) */
    sem_getvalue(sem, &sval);
    printf("\nsval = (%d)\n", sval);
    /* OUTPUT: sval = 0 (both processes using critical section) */

    /* sem_wait() — try to decrement
       value = 0 → BLOCKS HERE ⏳
       Process 3 waits until Process 1 or 2 calls sem_post()
       once either posts → value becomes 1
       Process 3 decrements → value back to 0
       Process 3 enters critical section ✅

       THIS IS THE KEY DEMONSTRATION:
       semaphore value=2 allows exactly 2 processes
       3rd process must wait ⏳
       ensures controlled access to critical section ✅ */
    ret = sem_wait(sem);

    /* reaches here only AFTER one of them called sem_post() */
    printf("\nret is (%d)\n", ret);
    /* ret = 0 means sem_wait() succeeded ✅ */

    printf("\nProcess 3: executing critical section\n");

    /* sem_post() — return ticket when done */
    sem_post(sem);

    /* sem_unlink() — remove semaphore from /dev/shm
       uncomment when all processes done:
       sem_unlink("/sem1"); */

    return 0;
}

/*
 * COMPLETE 3-PROCESS FLOW:
 * ─────────────────────────
 * Semaphore initial value = 2
 *
 * Terminal 1: ./1_sem
 *   sem_wait() → value 2→1 → enters critical section
 *   sleeping 20 seconds...
 *
 * Terminal 2: ./2_sem
 *   sem_wait() → value 1→0 → enters critical section ✅
 *   sleeping 10 seconds...
 *
 * Terminal 3: ./3_sem
 *   sem_wait() → value=0 → BLOCKS ⏳
 *   waiting...
 *
 * After 10 seconds:
 *   Process 2 sem_post() → value 0→1
 *   Process 3 UNBLOCKS → value 1→0 → enters ✅
 *
 * After 20 seconds:
 *   Process 1 sem_post() → value 0→1
 *
 * MUTEX vs SEMAPHORE:
 * ────────────────────
 * Mutex     → value always 0 or 1 (only 1 process at a time)
 * Semaphore → value can be N (N processes at a time) ✅
 * Semaphore is more flexible than mutex ✅
 */