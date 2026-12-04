/* Shared Memory Reader
   Opens existing shared memory and reads data from it
   usage:   ./2_shm_read
   compile: gcc 2_shm_read.c -lrt -o 2_shm_read
   run AFTER writer in Terminal 2 */

#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char *argv[])
{
    int fd;
    char *addr;
    struct stat len;  // used to get shared memory size

    /* STEP 1: shm_open() — open EXISTING shared memory
       "/shm_1"   = same name as writer used ✅
                    this is how unrelated processes find each other
                    both agree on same name — similar to FIFO path
       O_RDONLY   = reader only needs read access
       0          = no mode needed (not creating, just opening)

       shared memory already created by writer
       visible at /dev/shm/shm_1 ✅ */
    fd = shm_open("/shm_1", O_RDONLY, 0);
    if(fd == -1) {
        printf("\nshm_open error\n");
        return -1;
    }
    printf("\nshm_open success\n");

    /* STEP 2: fstat() — get shared memory size
       reader doesn't know how big the shared memory is
       fstat() fills struct stat with file/shm info
       len.st_size = actual size in bytes set by writer's ftruncate()
       use this as mmap() length ✅ */
    fstat(fd, &len);
    printf("Shared memory size = %ld bytes\n", (long)len.st_size);

    /* STEP 3: mmap() — map shared memory to reader's virtual memory
       NULL         = kernel chooses virtual address
       len.st_size  = size from fstat() (matches writer's ftruncate size)
       PROT_READ    = reader only needs read access
       MAP_SHARED   = shared mapping ✅
       fd           = file descriptor from shm_open()
       0            = start from beginning

       KEY POINT: this maps SAME physical RAM that writer wrote to
       reader's addr points to SAME shared RAM as writer's addr
       no data copying between processes ✅ fastest IPC! */
    addr = mmap(NULL, len.st_size, PROT_READ, MAP_SHARED, fd, 0);
    if(addr == MAP_FAILED) {
        printf("\nmmap error\n");
        return -1;
    }
    printf("Shared memory mapped to virtual address: %p\n", addr);

    /* STEP 4: close fd — no longer needed after mmap() */
    close(fd);

    /* STEP 5: read data from shared memory
       simply reading from virtual address = reading from shared RAM
       no read() system call needed
       no kernel involvement — direct memory access ✅
       THIS is why shared memory is the fastest IPC */
    printf("\nRead from shared memory: (%s)\n", addr);

    /* STEP 6: munmap() — unmap shared memory */
    munmap(addr, len.st_size);

    /* STEP 7: shm_unlink() — delete shared memory from /dev/shm
       removes /dev/shm/shm_1
       shared memory marked for deletion
       fully deleted when all processes unmap it ✅ */
    shm_unlink("/shm_1");

    exit(0);
}

/*
 * COMPLETE FLOW:
 * ──────────────
 * Terminal 1: ./1_shm_write "Hello_World"
 *   shm_open()   → creates /dev/shm/shm_1
 *   ftruncate()  → sets size to 11 bytes
 *   mmap()       → maps to writer's virtual address
 *   memcpy()     → writes "Hello_World" to shared RAM
 *   munmap()     → unmaps from writer
 *
 * Terminal 2: ./2_shm_read
 *   shm_open()   → opens /dev/shm/shm_1 ✅
 *   fstat()      → gets size = 11 bytes
 *   mmap()       → maps SAME RAM to reader's virtual address
 *   printf()     → reads "Hello_World" directly from RAM ✅
 *   shm_unlink() → deletes /dev/shm/shm_1
 *
 * IPC COMPARISON:
 * ────────────────
 * Pipe/FIFO/MQ → data copied: userspace→kernel→userspace (slow ❌)
 * Shared Memory → no copy: both access same RAM directly   (fast ✅)
 *
 * OUTPUT:
 * Terminal 1: Written to shared memory: (Hello_World)
 * Terminal 2: Read from shared memory:  (Hello_World) ✅
 */