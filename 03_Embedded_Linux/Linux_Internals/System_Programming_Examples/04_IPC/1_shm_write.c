/* Shared Memory Writer
   Creates shared memory and writes data into it
   usage:   ./1_shm_write <string>
   example: ./1_shm_write "Hello_World"
   compile: gcc 1_shm_write.c -lrt -o 1_shm_write
   run FIRST in Terminal 1 */

#include <fcntl.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char *argv[])
{
    int fd;
    size_t len;
    char *addr;

    /* STEP 1: shm_open() — create shared memory object
       "/shm_1"      = name, visible at /dev/shm/shm_1 ✅
       O_RDWR        = open for read and write
       O_CREAT       = create if doesn't exist
       0660          = permissions (owner+group read/write)

       returns file descriptor — same as open() for regular files
       BUT this fd points to shared memory in RAM, not disk ✅
       newly created shared memory size = 0 bytes ⚠️
       must call ftruncate() to set size */
    fd = shm_open("/shm_1", O_RDWR | O_CREAT, 0660);
    if(fd == -1) {
        printf("\nError creating shm\n");
        perror("shm_open");
        exit(-1);
    }
    printf("\nshm_open success, fd = %d\n", fd);

    /* get length of string to write
       shared memory size = exact size of our string */
    len = strlen(argv[1]);

    /* STEP 2: ftruncate() — set shared memory size
       new shared memory starts at 0 bytes
       must resize to fit our data ⚠️
       len = number of bytes needed for our string
       after this: /dev/shm/shm_1 is len bytes in size ✅ */
    if(ftruncate(fd, len) == -1) {
        perror("ftruncate");
        exit(-1);
    }
    printf("Shared memory resized to %ld bytes\n", (long)len);

    /* STEP 3: mmap() — map shared memory to process virtual memory
       NULL           = kernel chooses virtual address for mapping
       len            = size of mapping (same as ftruncate size)
       PROT_READ|PROT_WRITE = we need both read and write access
       MAP_SHARED     = changes written here visible to OTHER processes ✅
                        (if MAP_PRIVATE → changes private, not shared ❌)
       fd             = file descriptor from shm_open()
       0              = start mapping from beginning of shared memory

       returns virtual address in THIS process's address space
       writing to addr = writing to shared RAM ✅
       reader process maps SAME shared RAM → sees our data ✅ */
    addr = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if(addr == MAP_FAILED) {
        perror("mmap");
        exit(-1);
    }
    printf("Shared memory mapped to virtual address: %p\n", addr);

    /* STEP 4: close fd — no longer needed after mmap()
       mmap() keeps the shared memory alive independently
       closing fd does NOT unmap or delete shared memory ✅
       shared memory persists until shm_unlink() called */
    if(close(fd) == -1) {
        perror("close");
    }

    /* STEP 5: write data to shared memory
       memcpy copies argv[1] string into mapped virtual address
       since MAP_SHARED used → data immediately visible to reader ✅
       no kernel copy needed — directly writing to shared RAM ✅
       THIS is why shared memory is fastest IPC */
    memcpy(addr, argv[1], len);
    printf("Written to shared memory: (%s)\n", argv[1]);

    /* STEP 6: munmap() — unmap shared memory from virtual space
       good practice to unmap when done writing
       shared memory object still exists in /dev/shm ✅
       reader can still access it ✅ */
    munmap(addr, len);

    /* NOTE: shm_unlink() NOT called here
       reader still needs to access shared memory
       call shm_unlink("/shm_1") after reader is done
       or let reader call it ✅ */
    exit(0);
}

/*
 * WHAT HAPPENS IN MEMORY:
 * ────────────────────────
 * shm_open()   → creates /dev/shm/shm_1 (0 bytes)
 * ftruncate()  → resizes to len bytes in RAM
 * mmap()       → maps RAM region to writer's virtual address
 *
 * Writer virtual memory:
 * addr ──────────────────► [shared RAM region]
 *                                ↑
 * Reader virtual memory:         │
 * addr ──────────────────► [same shared RAM] ✅
 *
 * No copying between processes — both access SAME RAM ✅
 * Fastest IPC! ✅
 Real output
 Terminal 1
 ===========
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 1_shm_write.c -lrt -o 1_shm_write
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 2_shm_read.c -lrt -o 2_shm_read
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./1_shm_write "Hello_World"

shm_open success, fd = 3
Shared memory resized to 11 bytes
Shared memory mapped to virtual address: 0x7cc60098e000
Written to shared memory: (Hello_World)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

 Terminal 2
 ===========
 vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./2_shm_read

shm_open success
Shared memory size = 11 bytes
Shared memory mapped to virtual address: 0x7649b8c9c000

Read from shared memory: (Hello_World)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

 */