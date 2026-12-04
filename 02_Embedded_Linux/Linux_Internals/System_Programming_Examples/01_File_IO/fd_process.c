#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int fd;
    pid_t id;
    char buf[20];

    /* Step 1: Parent opens file BEFORE fork()
       So both parent and child will share this fd */
    fd = open("test.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if(fd < 0) {
        printf("File open failed\n");
        exit(-1);
    }

    /* Step 2: Write some content into file */
    write(fd, "HELLO WORLD", 11);

    /* Step 3: Reset offset to beginning so we can read */
    lseek(fd, 0, SEEK_SET);   // offset = 0 now

    /* Step 4: fork() — child gets DUPLICATE of parent's fd table
       BUT both fd point to SAME open file table entry (shared offset) */
    id = fork();

    if(id < 0) {
        printf("fork failed\n");
        exit(-1);
    }

    if(id == 0)
    {
        /* ── CHILD PROCESS ── */

        /* Step 5: Child reads 5 bytes
           offset starts at 0 (shared with parent)
           reads "HELLO", offset moves to 5 */
        read(fd, buf, 5);
        buf[5] = '\0';
        printf("\nChild read: %s\n", buf);  // prints "HELLO"
        printf("Child offset now at 5 (shared with parent)\n");

        /* Step 6: Child closes fd not resets the offset— it's done */
        close(fd); 

        exit(0);
    }
    else
    {
        /* ── PARENT PROCESS ── */

        /* Step 7: Parent waits for child to finish first
           By the time parent reads, child already moved offset to 5 */
        wait(NULL);

        /* Step 8: Parent reads 5 bytes
           offset is now at 5 (because child moved it!)
           reads "WORLD" not "HELLO" — shared offset effect ⚠️ */
        read(fd, buf, 6);
        buf[6] = '\0';
        printf("\nParent read: %s\n", buf);  // prints "WORLD"
        printf("Parent offset now at 10 — child affected parent's read!\n");

        /* Step 9: Parent closes fd */
        close(fd);
    }

    return 0;
}
/*Output 
Content of test.txt
HELLO WORLD

vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc fd_process.c -o fd_process
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./fd_process 

Child read: HELLO
Child offset now at 5 (shared with parent)

Parent read:  WORLD
Parent offset now at 10 — child affected parent's read!
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

Best Practice
// BEST FIX — open file after fork(), each gets independent offset
id = fork();
if(id == 0) {
    int fd = open("test.txt", O_RDONLY);  // child opens its own ✅
    read(fd, buf, 5);
    close(fd);
}
else {
    int fd = open("test.txt", O_RDONLY);  // parent opens its own ✅
    read(fd, buf, 5);
    close(fd);
}

*/