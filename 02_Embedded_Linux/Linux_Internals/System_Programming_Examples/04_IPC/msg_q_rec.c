/* Message Queue Receiver
   usage: ./msg_q_rec <queuename>
   example: ./msg_q_rec /new
   compile: gcc msg_q_rec.c -lrt -o msg_q_rec */

#include <fcntl.h>
#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char **argv)
{
    mqd_t queue;          // message queue descriptor
    struct mq_attr attrs; // queue attributes
    char *msg_ptr;        // buffer to receive message
    ssize_t recvd;        // number of bytes received

    if(argc < 2) {
        fprintf(stderr, "Usage: %s <queuename>\n", argv[0]);
        return 1;
    }

    /* mq_open() — open existing queue for reading
       O_RDONLY   = open for reading only (receiver)
       O_CREAT    = create if doesn't exist
       S_IRUSR|S_IWUSR = user read/write permissions
       NULL       = default attributes

       KEY POINT: sender and receiver use SAME queue name "/new"
       this is how two unrelated processes find each other
       similar to FIFO path but queue lives in /dev/mqueue ✅ */
    queue = mq_open(argv[1], O_RDONLY | O_CREAT, S_IRUSR | S_IWUSR, NULL);
    if(queue == (mqd_t)-1) {
        perror("mq_open");
        return 1;
    }

    /* get queue attributes to know message size
       IMPORTANT: receive buffer must be >= mq_msgsize
       otherwise mq_receive() fails ❌ */
    if(mq_getattr(queue, &attrs) == -1) {
        perror("mq_getattr");
        mq_close(queue);
        return 1;
    }

    /* allocate receive buffer using calloc()
       size = mq_msgsize (max message size)
       calloc() initializes to zero ✅
       ensures no garbage in buffer before receiving */
    msg_ptr = calloc(1, attrs.mq_msgsize);
    if(msg_ptr == NULL) {
        perror("calloc");
        mq_close(queue);
        return 1;
    }

    /* mq_receive() — receive message from queue
       queue          = queue descriptor
       msg_ptr        = buffer to store received message
       attrs.mq_msgsize = buffer size (must be >= mq_msgsize)
       NULL           = don't care about priority of received message
                        pass &priority (unsigned int) to get priority ✅

       KEY DIFFERENCE from PIPE/FIFO:
       PIPE  → reads bytes, no message boundary
       MQ    → reads complete message as one unit ✅
               entire "Hello_Test_String" received at once
               no partial reads possible ✅

       PRIORITY:
       if multiple messages in queue with different priorities
       mq_receive() automatically returns HIGHEST priority first ✅
       PIPE/FIFO cannot do this ❌

       BLOCKING:
       if queue is EMPTY → mq_receive() BLOCKS ⏳
       waits until sender sends something
       same behavior as read() on empty FIFO ✅ */
    recvd = mq_receive(queue, msg_ptr, attrs.mq_msgsize, NULL);
    if(recvd == -1) {
        perror("mq_receive");
        free(msg_ptr);
        mq_close(queue);
        return 1;
    }

    printf("\nReceived message in queue = (%s)\n", msg_ptr);
    printf("Message size received = (%ld) bytes\n", recvd);

    /* free allocated buffer */
    free(msg_ptr);

    /* mq_close() — close queue descriptor
       queue still exists in /dev/mqueue after this
       to fully delete: mq_unlink("/new") ✅ */
    mq_close(queue);

    /* mq_unlink() — removes queue from /dev/mqueue
       call this when queue no longer needed
       mq_unlink(argv[1]); */

    return 0;
}

/*
 * COMPLETE FLOW:
 * ──────────────
 * Terminal 2: ./msg_q_send /new Hello_Test_String
 *   → creates /dev/mqueue/new
 *   → sends "Hello_Test_String" with priority 0
 *   → mq_maxmsg=10, mq_msgsize=8192 (defaults)
 *   → closes queue (message stays in queue)
 *
 * Terminal 1: ./msg_q_rec /new
 *   → opens same /dev/mqueue/new
 *   → mq_receive() gets "Hello_Test_String" ✅
 *   → prints received message
 *
 * KEY ADVANTAGES OVER PIPE/FIFO:
 * ────────────────────────────────
 * 1. Message boundaries preserved ✅ (no partial reads)
 * 2. Priority support ✅ (high priority first)
 * 3. Sender can exit before receiver opens queue ✅
 *    (message stays in queue — impossible with PIPE)
 * 4. Both directions possible (O_RDWR) ✅
 * 5. Unrelated processes communicate easily ✅
 *
 * OUTPUT:
 * Received message in queue = (Hello_Test_String)
 * Message size received = (17) bytes
 */