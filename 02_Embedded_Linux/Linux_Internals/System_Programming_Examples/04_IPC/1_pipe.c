/* Demo: pipe() basic usage — single process writes then reads
   Shows that pipe is a FIFO byte stream:
   - data goes in via fd[1] (write end)
   - data comes out via fd[0] (read end)
   - read() removes data from pipe — partial reads are possible */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int  fd[2];       /* fd[0] = read end, fd[1] = write end */
    char buff[50];
    char data[50];

    /* pipe() creates the pipe and opens both ends
       fd[0] → read end
       fd[1] → write end */
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    /* prepare data to send through the pipe */
    sprintf(buff, "PIPE data flow demo:");

    /* write entire string into the write end fd[1]
       kernel stores it in its internal pipe buffer
       strlen(buff) = 20 bytes written */
    write(fd[1], buff, strlen(buff));

    /* ── READ 1: read first 5 bytes from pipe ──
       pipe contains: "PIPE data flow demo:"
       read(fd[0], data, 5) pulls out first 5 bytes → "PIPE "
       pipe now contains: "data flow demo:"
       NOTE: data buffer is not null-terminated automatically!
             we manually null-terminate below for safe printf */
    memset(data, 0, sizeof(data));   /* clear buffer before each read */
    read(fd[0], data, 5);
    printf("%s\n", data);            /* prints: PIPE  */

    /* ── READ 2: read next 5 bytes ──
       pipe contains: "data flow demo:"
       pulls out → "data "
       pipe now contains: "flow demo:" */
    memset(data, 0, sizeof(data));
    read(fd[0], data, 5);
    printf("%s\n", data);            /* prints: data  */

    /* ── READ 3: read next 10 bytes ──
       pipe contains: "flow demo:"
       pulls out → "flow demo:"
       pipe is now empty */
    memset(data, 0, sizeof(data));
    read(fd[0], data, 10);
    printf("%s\n", data);            /* prints: flow demo: */

    /* close both ends — good practice even at program exit */
    close(fd[0]);
    close(fd[1]);

    return 0;
}

/* OUTPUT — pipe is a FIFO stream, reads come out in order written:

   PIPE          ← first 5 bytes
   data          ← next 5 bytes
   flow demo:    ← next 10 bytes

   KEY OBSERVATIONS:
   ─────────────────
   1. Data comes out in exact order it went in (FIFO)
   2. Each read() removes data from pipe — not reusable
   3. Partial reads are fine — pipe holds remaining bytes for next read()
   4. This demo uses a single process — real use case is parent+child
      where one process writes and the other reads
*/