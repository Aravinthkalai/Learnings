#include <sys/wait.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUF_SIZE 50

int main(int argc, char *argv[])
{
    int pfd[2], loop = 0;
    char buf[BUF_SIZE] = {};
    ssize_t numRead;

    /* create pipe — fd[0]=read end, fd[1]=write end */
    if(pipe(pfd) == -1)
        exit(-1);

    switch(fork()) {

        case -1:
            exit(-1);

        case 0:
            /* ── CHILD PROCESS ── */

            /* STEP 1: close unused write end (golden rule) */
            if(close(pfd[1]) == -1)
                exit(-1);

            for(;;) {
                strcpy(buf, "");

                /* STEP 2: read data from pipe */
                numRead = read(pfd[0], buf, BUF_SIZE);

                if(numRead == -1)
                    exit(-1);

                if(numRead == 0) {
                    printf("\nchild: parent closed write end\n");
                    break;
                }

                /* STEP 3: child received data, prints it */
                printf("\nchild: data received = (%s)\n", buf);

                /* STEP 4: THIS IS THE KEY MOMENT
                   child closes its READ end (pfd[0]) immediately after
                   reading first message
                   child is saying "I don't want to read anymore"
                   NOW pipe has NO read end open anywhere ⚠️ */
                printf("\nchild: closing read end now!\n");
                close(pfd[0]);

                /* STEP 5: child sleeps 10 seconds
                   during this time parent keeps trying to write
                   but nobody is reading anymore!
                   parent will get SIGPIPE ❌ */
                sleep(10);
            }

            /* this close will FAIL because already closed above
               but kept for completeness */
            if(close(pfd[0]) == -1)
                exit(-1);
            break;

        default:
            /* ── PARENT PROCESS ── */

            /* STEP 1: close unused read end (golden rule) */
            if(close(pfd[0]) == -1)
                exit(-1);

            /* STEP 2: parent writes first message to pipe
               child reads this successfully ✅ */
            printf("\nParent: sending to child = (%s)\n", argv[1]);
            write(pfd[1], argv[1], strlen(argv[1]));

            /* STEP 3: parent keeps writing in infinite loop
               BUT child already closed its read end!
               pipe now has:
               write end → open (parent has it)
               read  end → CLOSED (child closed it!)
               Writing to pipe with no reader = SIGPIPE ❌ */
            while(1) {
                sleep(2);
                printf("\nParent: about to write data to pipe\n");

                /* THIS LINE TRIGGERS SIGPIPE:
                   parent writes to pipe
                   but child already closed read end
                   kernel detects no reader exists
                   kernel sends SIGPIPE to parent
                   default action = parent terminates ❌ */
                write(pfd[1], "test", 4);
            }
            exit(0);
    }
}

/*
 * EXECUTION FLOW:
 * ───────────────
 * t=0:  pipe created, fork() called
 * t=0:  parent closes fd[0] ✅
 * t=0:  child  closes fd[1] ✅
 * t=0:  parent writes argv[1] → pipe
 * t=0:  child  reads argv[1] ✅ prints it
 * t=0:  child  closes fd[0] ← READ END GONE! ⚠️
 * t=0:  child  sleeps 10 seconds
 *
 * t=2:  parent wakes, writes "test" to pipe
 *       BUT read end is closed!
 *       kernel sends SIGPIPE to parent ❌
 *       parent terminates immediately!
 *       printf("about to write") prints
 *       but write() never completes → SIGPIPE ❌
 *
 * SIGPIPE TRIGGER CONDITION:
 * ───────────────────────────
 * write end open  ✅ (parent has it)
 * read  end CLOSED ❌ (child closed it)
 *              ↓
 * write() called on this pipe
 *              ↓
 * SIGPIPE sent to parent → parent dies ❌
 *
 * OUTPUT:
 * ────────
 * Parent: sending to child = (Hello)
 * child:  data received = (Hello)
 * child:  closing read end now!
 * parent: about to write data to pipe
 * Broken pipe                          ← SIGPIPE kills parent ❌
 *
 * HOW TO HANDLE SIGPIPE INSTEAD OF DYING:
 * ─────────────────────────────────────────
 * signal(SIGPIPE, SIG_IGN);  // ignore SIGPIPE
 * then write() returns -1 with errno = EPIPE
 * process can handle it gracefully instead of dying ✅

 Output
 ========
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 4_pipe_child.c -lpthread -o 4_pipe_child
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./4_pipe_child "Hello" | ts "%H:%M:%.S"
03:18:31.481919 
03:18:31.481994 Parent: sending to child = (Hello)
03:18:31.482000 
03:18:31.482004 child: data received = (Hello)
03:18:31.482008 
03:18:31.482012 child: closing read end now!
03:18:33.463257 
03:18:33.463424 Parent: about to write data to pipe
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

 parent dies exactly at write() after child closed read end. 
 The 2 second gap confirms sleep(2) in parent's while loop. 
 SIGPIPE killed parent silently after that last printf.

 */