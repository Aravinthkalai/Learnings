/* Named Semaphore - Process 1
   Creates semaphore with value=2
   meaning 2 processes can enter critical section simultaneously
   compile: gcc 1_sem.c -lpthread -o 1_sem
   run FIRST in Terminal 1 */

#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <unistd.h>

int main()
{
    int flags, sval;
    unsigned int value;
    sem_t *sem;

    /* sem_open() — create named semaphore
       "/sem1"        = name, visible at /dev/shm/sem1 ✅
       O_CREAT|O_RDWR = create if not exists, open for read+write
       0660           = permissions (owner+group read/write)
       2              = INITIAL VALUE = 2
                        means 2 processes can enter critical section
                        at same time simultaneously ✅
                        think of it as 2 "tickets" available */
    sem = sem_open("/sem1", O_CREAT | O_RDWR, 0660, 1);
    if(sem == SEM_FAILED) {
        perror("sem_open fail");
        return -1;
    } else {
        printf("\nsem_open success\n");
    }

    /* get current value before sem_wait()
       should print 2 (initial value) */
    sem_getvalue(sem, &sval);
    printf("\nbefore sem_wait: semaphore value = (%d)\n", sval);
    /* OUTPUT: semaphore value = 2 */

    /* sem_wait() — decrement semaphore
       value was 2 → now becomes 1
       value > 0 so NO blocking, proceeds immediately ✅
       Process 1 "takes one ticket" */
    sem_wait(sem);

    /* get value after sem_wait()
       should print 1 (decremented from 2) */
    sem_getvalue(sem, &sval);
    printf("\nafter sem_wait: semaphore value = (%d)\n", sval);
    /* OUTPUT: semaphore value = 1
       still 1 ticket available → Process 2 can also enter ✅ */

    printf("\nProcess 1: Executing Critical section\n");

    /* sleep(20) simulates Process 1 doing work in critical section
       during this 20 seconds:
       Process 2 runs → value=1 → enters immediately ✅
       Process 3 runs → value=0 → BLOCKS at sem_wait() ⏳
       demonstrates semaphore value = 2 allows 2 processes ✅ */
    sleep(20);

    /* sem_post() — increment semaphore
       Process 1 finished critical section
       "returns its ticket" → value goes back up
       if Process 3 blocked → it unblocks now ✅ */
    sem_post(sem);
    printf("\nProcess 1: critical section done\n");

    /* get value after sem_post()
       should print 1 (Process 2 still has its ticket) */
    sem_getvalue(sem, &sval);
    printf("\nafter sem_post: semaphore value = (%d)\n", sval);

    /* sem_unlink() commented out — semaphore kept for other processes
       uncomment to delete: sem_unlink("/sem1"); */

    return 0;
}

/*
 * EXECUTION FLOW WITH ALL 3 PROCESSES:
 * ──────────────────────────────────────
 * Initial value = 2 (2 tickets)
 *
 * Process1 sem_wait() → value 2→1, enters ✅ (1 ticket left)
 * Process2 sem_wait() → value 1→0, enters ✅ (0 tickets left)
 * Process3 sem_wait() → value=0, BLOCKS ⏳ (no tickets!)
 *
 * Process1 sem_post() → value 0→1 ✅
 * Process3 UNBLOCKS   → value 1→0, enters ✅
 *
 * This is the power of semaphore value=2:
 * allows exactly 2 processes simultaneously ✅

 Output
 =======

 Terminal 1
 ===========
 vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_sem 

sem_open success

before sem_wait: semaphore value = (1)

after sem_wait: semaphore value = (0)

Process 1: Executing Critical section

Process 1: critical section done

after sem_post: semaphore value = (0)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

Terminal 2
===========
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_sem 

sem_open success

semaphore value = (0)

Process 2: executing critical section

ret is (0)

Process 2: critical section done

Process 2: executed critical section
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 


Output 2
=========
Terminal 1
==========
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_sem 

sem_open success

before sem_wait: semaphore value = (1)

after sem_wait: semaphore value = (0)

Process 1: Executing Critical section

Process 1: critical section done

after sem_post: semaphore value = (0)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

Terminal 2
===========
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_sem 

sem_open success

semaphore value = (0)

Process 2: executing critical section

ret is (0)

Process 2: critical section done

Process 2: executed critical section
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

Terminal 3
==========
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./3_sem 

sem_open success

sval = (0)

ret is (0)

Process 3: executing critical section
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

 */