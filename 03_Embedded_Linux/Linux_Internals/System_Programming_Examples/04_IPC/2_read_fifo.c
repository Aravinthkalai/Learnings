// C program to implement FIFO reader side
// This process reads data from FIFO
// Run this in Terminal 2

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main()
{
    int fd1;
    char str1[80];

    /* same FIFO path as writer — this is how two UNRELATED processes
       find each other without parent-child relationship
       both processes just agree on same path ✅
       this is impossible with regular pipes! */
    char *myfifo = "/tmp/myfifo";

    /* open FIFO for READ ONLY
       IMPORTANT: open() BLOCKS here until writer opens the other end!
       reader waits until writer process (1_write_fifo) opens FIFO ⏳
       once writer opens → both unblock and proceed ✅
       this blocking behavior ensures both sides ready before data flows */
    fd1 = open(myfifo, O_RDONLY);

    /* keep reading in infinite loop
       simulates continuous data receiving like a client ✅ */
    while(1)
    {
        /* read() BLOCKS here if FIFO is empty ⏳
           waits until writer writes something
           returns data in SAME ORDER writer wrote it
           (FIFO = First In First Out guaranteed ✅)

           writer wrote "hello" first → reader gets "hello" first
           writer wrote "Test String" next → reader gets it next ✅ */
        read(fd1, str1, 80);

        /* print received data
           "User1:" prefix added to show which process printed */
        printf("User1: %s\n", str1);
    }

    /* close FIFO — not reached due to infinite loop
       Ctrl+C used to stop */
    close(fd1);
    return 0;
}

/*
 * HOW IT ALL WORKS TOGETHER:
 * ───────────────────────────
 * 1. Writer calls mkfifo() → creates /tmp/myfifo in filesystem
 * 2. Writer calls open(O_WRONLY) → BLOCKS waiting for reader ⏳
 * 3. Reader calls open(O_RDONLY) → BOTH unblock ✅
 * 4. Writer types "hello" → write() → FIFO buffer
 * 5. Reader's read() unblocks → reads "hello" → prints "User1: hello"
 * 6. Repeat for every message ✅
 *
 * KEY POINTS:
 * ───────────
 * Two separate terminals = two unrelated processes ✅
 * No fork() needed — FIFO allows unrelated process communication
 * FIFO visible in filesystem: ls -l /tmp/myfifo
 * Data order guaranteed: first written = first read ✅
 * Both open() calls BLOCK until both sides ready ✅
 *
 * PIPE vs FIFO in this example:
 * ──────────────────────────────
 * Could we use regular pipe here? ❌ NO
 * These are two separate unrelated processes
 * pipe() only works between parent-child (related processes)
 * FIFO works here because it has a filesystem name
 * both processes find each other via /tmp/myfifo ✅
 *
 * OUTPUT Terminal 2:
 * User1: hello          ← received from writer ✅
 * User1: Test String    ← received in same order ✅
 * ^C                    ← Ctrl+C to stop
 */