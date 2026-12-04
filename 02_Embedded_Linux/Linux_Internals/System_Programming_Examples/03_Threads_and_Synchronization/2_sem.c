/* Named Semaphore - Process 2
   Opens existing semaphore created by Process 1
   compile: gcc 2_sem.c -lpthread -o 2_sem
   run in Terminal 2 AFTER Terminal 1 */

#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <unistd.h>

int main()
{
    int ret, sval;
    sem_t *sem;

    /* sem_open() — open EXISTING semaphore
       NO O_CREAT flag — semaphore already created by Process 1
       O_RDWR — need both read and write for sem_wait/post ✅
       NO mode or value needed — already set by Process 1

       uses SAME name "/sem1" to find the semaphore
       visible at /dev/shm/sem1 ✅ */
    sem = sem_open("/sem1", O_RDWR);
    if(sem == SEM_FAILED) {
        perror("sem_open fail");
        return -1;
    } else {
        printf("\nsem_open success\n");
    }

    /* get current value
       if Process 1 already ran sem_wait():
       value should be 1 (was 2, Process1 took one ticket) */
    sem_getvalue(sem, &sval);
    printf("\nsemaphore value = (%d)\n", sval);
    /* OUTPUT: semaphore value = 1 */

    /* sem_wait() — decrement semaphore
       value was 1 → now becomes 0
       value > 0 so NO blocking, enters immediately ✅
       Process 2 "takes last ticket"
       Now value = 0 → Process 3 will block! ⏳ */
    ret = sem_wait(sem);

    printf("\nProcess 2: executing critical section\n");

    /* sleep(10) simulates Process 2 doing work
       during this time Process 3 is BLOCKED at sem_wait()
       because value = 0 (no tickets left) ⏳ */
    sleep(10);

    printf("\nret is (%d)\n", ret);
    /* ret = 0 means sem_wait() succeeded ✅ */

    printf("\nProcess 2: critical section done\n");

    /* sem_post() — increment semaphore
       "returns ticket" → value goes from 0 to 1
       Process 3 was blocked → now UNBLOCKS ✅ */
    sem_post(sem);
    printf("\nProcess 2: executed critical section\n");

    /* sem_unlink() commented — kept for Process 3
       uncomment to delete: sem_unlink("/sem1"); */

    return 0;
}