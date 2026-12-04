#include <sys/wait.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUF_SIZE 50

/*
 * ============================================================
 * PIPE DOCUMENTATION
 * ============================================================
 *
 * WHAT IS A PIPE?
 * ───────────────
 * A pipe is a one-way communication channel between two processes.
 * Data flows in one direction only:
 * Parent writes ──► [PIPE kernel buffer] ──► Child reads
 * fd[1] (write end)                          fd[0] (read end)
 *
 * HOW fd[0] AND fd[1] EXIST IN BOTH PROCESSES:
 * ─────────────────────────────────────────────
 * pipe(pfd) creates fd[0] and fd[1] BEFORE fork()
 * fork() copies parent's ENTIRE file descriptor table to child
 * So child automatically inherits BOTH fd[0] and fd[1]
 * even though child never explicitly opened fd[1]!
 *
 * After fork():
 * Parent: fd[0]=open  fd[1]=open  (has both ends)
 * Child:  fd[0]=open  fd[1]=open  (inherited both from fork())
 *
 * GOLDEN RULE — Close unused end FIRST before doing actual work:
 * ──────────────────────────────────────────────────────────────
 * Child  → close fd[1] (write end) FIRST → then read  from fd[0]
 * Parent → close fd[0] (read  end) FIRST → then write to  fd[1]
 *
 * DIAGRAM — After fork() vs After closing unused:
 * ────────────────────────────────────────────────
 * After fork() (messy):
 * Parent: fd[1]────►[PIPE]────►fd[0]  (has both ends open ⚠️)
 * Child:  fd[1]────►[PIPE]────►fd[0]  (has both ends open ⚠️)
 *
 * After closing unused (clean):
 * Parent: fd[1]────►[PIPE]────►          (only write end)
 *                   [PIPE]────►fd[0]     (only read end) :Child
 * Clean one-way: Parent fd[1] ──►[PIPE]──► Child fd[0] ✅
 *
 * WHY CLOSE UNUSED ENDS? (EOF EXPLANATION):
 * ──────────────────────────────────────────
 * EOF = "no more data will ever come"
 * Kernel sends EOF only when ALL write ends (fd[1]) are closed
 * If even ONE fd[1] is open anywhere → EOF never sent
 *
 * SCENARIO 1 — Child forgets to close fd[1] ❌
 * ─────────────────────────────────────────────
 * Child never calls close(pfd[1])
 * Parent writes "Hello" → Child reads "Hello" ✅
 * Parent closes its fd[1] ✅
 * Kernel checks: "any fd[1] still open?"
 * Child's fd[1] → STILL OPEN! (inherited from fork, never closed)
 * Kernel thinks: "child can still write more data!"
 * EOF never sent ❌
 * Child stuck at read() forever ⏳
 * Output:
 *   data received = Hello
 *   (program hangs here forever...) ❌
 *
 * SCENARIO 2 — Parent forgets to close fd[0] ❌
 * ─────────────────────────────────────────────
 * Parent never calls close(pfd[0])
 * Parent writes "Hello" → but parent has fd[0] open
 * Parent may accidentally READ its own data before child gets it!
 * Parent steals "Hello" from pipe ❌
 * Child reads → gets nothing ❌
 * Data corruption / loss ❌
 *
 * SCENARIO 3 — Both forget to close unused ends ❌
 * ──────────────────────────────────────────────────
 * Parent: fd[0] open + fd[1] open
 * Child:  fd[0] open + fd[1] open
 * Parent writes "Hello"
 * Either parent or child could read it — complete chaos ❌
 * EOF never comes → program hangs forever ❌
 *
 * CORRECT SCENARIO — Both close unused ends ✅
 * ─────────────────────────────────────────────
 * Parent closes fd[0] ✅ → Child closes fd[1] ✅
 * Parent writes "Hello" → Child reads "Hello" ✅
 * Parent closes fd[1] → All write ends closed
 * Kernel sends EOF → Child exits cleanly ✅
 *
 * WATER ANALOGY:
 * ──────────────
 * Pipe     = water pipeline
 * fd[1]    = inlet valve (water goes IN)
 * fd[0]    = tap         (water comes OUT)
 * EOF      = water supply permanently shut off
 * close()  = sealing a valve
 *
 * Child forgets to seal its inlet:
 * → pipeline thinks water can still come from child's side
 * → tap never runs dry → child waits at tap forever ❌
 *
 * Parent forgets to seal its tap:
 * → parent accidentally drinks water meant for child
 * → child gets nothing from tap ❌
 *
 * Both seal unused ends:
 * → clean one-way flow
 * → water stops when parent done pumping
 * → child's tap runs dry = EOF ✅
 * ============================================================
 */

int main(int argc, char *argv[])
{
    int pfd[2];          // pfd[0] = read end, pfd[1] = write end
    char buf[BUF_SIZE] = {};
    ssize_t numRead;

    /* pipe() creates two file descriptors:
       pfd[0] → read  end (data comes OUT here)
       pfd[1] → write end (data goes IN here)
       MUST call pipe() BEFORE fork() so both processes inherit it */
    if(pipe(pfd) == -1)
        exit(-1);

    /* fork() copies parent's fd table to child
       child automatically gets BOTH pfd[0] and pfd[1] open
       even though child never explicitly opened them
       this is why each process must close its unused end ⚠️ */
    switch(fork()) {

        case -1:
            exit(-1);

        case 0:
            /* ── CHILD PROCESS ── */

            /* STEP 1: Close write end FIRST (golden rule)
               child inherited fd[1] from fork() — must close explicitly
               if NOT closed → EOF never comes → child hangs forever ❌
               (see SCENARIO 1 in documentation above) */
            if(close(pfd[1]) == -1)
                exit(-1);

            printf("\nChild: closed write end fd[1], now reading...\n");

            /* STEP 2: Read from pipe until EOF */
            for(;;) {
                strcpy(buf, "");

                /* read() BLOCKS if pipe empty, waiting for data ⏳
                   returns >0 when data available
                   returns  0 when ALL write ends closed (EOF) ✅ */
                numRead = read(pfd[0], buf, BUF_SIZE);

                if(numRead == -1)
                    exit(-1);

                if(numRead == 0) {
                    /* EOF — parent closed fd[1] + child closed fd[1] earlier
                       ALL write ends now closed → kernel sent EOF ✅ */
                    printf("\nChild: got EOF, parent closed write end\n");
                    break;
                }

                /* received data from parent — print it */
                printf("\nChild: data received = (%s)\n", buf);
            }

            /* STEP 3: Close read end — child done reading */
            if(close(pfd[0]) == -1)
                exit(-1);

            printf("\nChild: exiting cleanly\n");
            break;

        default:
            /* ── PARENT PROCESS ── */

            /* STEP 1: Close read end FIRST (golden rule)
               if NOT closed → parent may steal data meant for child ❌
               (see SCENARIO 2 in documentation above) */
            if(close(pfd[0]) == -1)
                exit(-1);

            printf("\nParent: closed read end fd[0]\n");
            printf("\nParent: sending to child = (%s)\n", argv[1]);

            /* STEP 2: Write data into pipe
               data travels through kernel buffer
               child reads this from pfd[0] */
            write(pfd[1], argv[1], strlen(argv[1]));

            /* simulate parent doing other work
               child blocked at read() waiting ⏳ */
            sleep(2);

            /* STEP 3: Close write end
               THIS triggers EOF on child side:
               parent fd[1] closed  ✅
               child  fd[1] already closed ✅
               ALL write ends closed → EOF sent to child ✅ */
            if(close(pfd[1]) == -1)
                exit(-1);

            printf("\nParent: closed write end, child will get EOF\n");

            /* wait for child to finish */
            wait(NULL);
            exit(0);
    }
}

/*
 * EXECUTION FLOW:
 * ───────────────
 * t=0: pipe() creates fd[0] and fd[1]
 * t=0: fork() — child inherits BOTH fd[0] and fd[1]
 * t=0: parent closes fd[0] ✅ | child closes fd[1] ✅
 * t=0: parent writes argv[1] into pipe
 * t=0: child reads data from pipe → prints it
 * t=2: parent closes fd[1] → ALL write ends closed → EOF ✅
 * t=2: child gets EOF → breaks loop → exits
 * t=2: parent wait() returns → parent exits ✅
 *
 * OUTPUT WITH ARGUMENT:
 * $ ./pipe_demo "Hello"
 * Parent: closed read end fd[0]
 * Parent: sending to child = (Hello)
 * Child:  closed write end fd[1], now reading...
 * Child:  data received = (Hello)
 * Parent: closed write end, child will get EOF
 * Child:  got EOF, parent closed write end
 * Child:  exiting cleanly ✅
 *
 * OUTPUT WITHOUT ARGUMENT:
 * $ ./pipe_demo
 * Parent: sending to child = ((null)) ← always pass argument ⚠️

Real output:
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 3_pipe_child.c -lpthread -o 3_pipe_child
vboxuser@ubuntu:~/Desktop/sys_prog_code$ stdbuf -oL ./3_pipe_child "Hello" | ts "%H:%M:%.S"
03:06:28.364230 
03:06:28.364986 Parent: closed read end fd[0]
03:06:28.365021 
03:06:28.365032 Parent: sending to child = (Hello)
03:06:28.365042 
03:06:28.365051 Child: closed write end fd[1], now reading...
03:06:28.365061 
03:06:28.365070 Child: data received = (Hello)
03:06:30.347313 
03:06:30.347499 Parent: closed write end, child will get EOF
03:06:30.347528 
03:06:30.347547 Child: got EOF, parent closed write end
03:06:30.347566 
03:06:30.347584 Child: exiting cleanly
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

 */