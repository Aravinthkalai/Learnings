// C program to implement FIFO writer side
// This process writes data into FIFO
// Run this in Terminal 1

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main()
{
    int fd;

    /* FIFO path in filesystem — this is what makes it a NAMED pipe
       unlike regular pipe, this has a name visible in filesystem
       both unrelated processes use this SAME path to communicate ✅
       you can verify: ls -l /tmp/myfifo → shows 'p' for pipe */
    char *myfifo = "/tmp/myfifo";

    char arr2[80];

    /* mkfifo() creates the named pipe in filesystem
       0660 = owner and group can read/write
       if FIFO already exists → returns -1 (ignored here)
       FIFO appears as a special file in /tmp/ ✅
       this is the KEY difference from pipe() —
       pipe() has no filesystem name, mkfifo() does ✅ */
    mkfifo(myfifo, 0660);

    /* open FIFO for WRITE ONLY
       IMPORTANT: open() BLOCKS here until reader opens the other end!
       writer waits until reader process (2_read_fifo) opens FIFO ⏳
       once reader opens → both unblock and proceed ✅
       this is different from regular files which open immediately */
    fd = open(myfifo, O_WRONLY);

    /* keep writing in infinite loop
       simulates continuous data sending like a server ✅ */
    while(1)
    {
        printf("\nEnter string to be sent via FIFO\n");

        /* read user input from keyboard */
        fgets(arr2, 80, stdin);

        /* write input string into FIFO
           strlen(arr2)+1 → +1 includes null terminator
           so reader gets complete string ✅
           data goes into FIFO in order written
           reader will get it in same order (FIFO = First In First Out) */
        write(fd, arr2, strlen(arr2)+1);

        /* NOTE: data flows:
           keyboard → arr2 → write(fd) → FIFO → reader process
           two completely unrelated processes communicating ✅
           no parent-child relationship needed! */
    }

    /* close FIFO — reader will get EOF
       not reached in this example due to infinite loop
       Ctrl+C used to stop */
    close(fd);
    return 0;
}

/*
 * HOW TO RUN:
 * ───────────
    Terminal 1
    ==========
    vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 2_read_fifo.c -o 2_read_fifo
    vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_write_fifo 

    Enter string to be sent via FIFO
    Hello             

    Enter string to be sent via FIFO
    Test String 

    Enter string to be sent via FIFO
    ^C
    vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

    Terminal 2
    ==========
    vboxuser@ubuntu:~/Desktop/sys_prog_code$ sudo apt install moreutils^C
    vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_read_fifo 
    User1: Hello

    User1: Test String

    ^C
    vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
 */