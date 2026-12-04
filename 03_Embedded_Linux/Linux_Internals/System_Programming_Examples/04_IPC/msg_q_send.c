/* Message Queue Sender
   usage: ./msg_q_send <queuename> <message>
   example: ./msg_q_send /new Hello_Test_String
   compile: gcc msg_q_send.c -lrt -o msg_q_send */

#include <fcntl.h>
#include <limits.h>
#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char **argv)
{
    mqd_t queue;          // message queue descriptor (like fd for files)
    struct mq_attr attrs; // to store queue attributes
    size_t msg_len;

    /* check arguments
       argv[1] = queue name (must start with /)
       argv[2] = message to send */
    if(argc < 3) {
        fprintf(stderr, "Usage: %s <queuename> <message>\n", argv[0]);
        return 1;
    }

    /* mq_open() — create or open message queue
       argv[1]        = queue name e.g. "/new"
       O_WRONLY       = open for writing only (sender)
       O_CREAT        = create if doesn't exist
       0660           = permissions
       NULL           = use default attributes
                        default: mq_maxmsg=10, mq_msgsize=8192

       IMPORTANT: queue name must start with '/'
       Queue visible at /dev/mqueue/new after creation ✅
       Unlike PIPE/FIFO — unrelated processes can use this
       just by knowing the queue name ✅ */
    queue = mq_open(argv[1], O_WRONLY | O_CREAT, 0660, NULL);
    if(queue == (mqd_t)-1) {
        perror("mq_open");
        return 1;
    }

    /* mq_getattr() — get current queue attributes
       fills attrs struct with:
       mq_maxmsg  = max messages queue can hold (default=10)
       mq_msgsize = max size of each message in bytes (default=8192)
       mq_curmsgs = how many messages currently in queue */
    if(mq_getattr(queue, &attrs) == -1) {
        perror("mq_getattr");
        mq_close(queue);
        return 1;
    }

    /* print queue attributes — matches diagram:
       mq_maxmsg  = HEIGHT of queue (how many messages)
       mq_msgsize = WIDTH  of queue (how big each message) */
    printf("\nmessage queue mq_maxmsg=(%d), mq_msgsize=(%d)\n",
           (int)attrs.mq_maxmsg, (int)attrs.mq_msgsize);

    /* validate message size
       message must fit within mq_msgsize limit
       unlike PIPE which has no message boundary concept
       here each message is a discrete unit ✅ */
    msg_len = strlen(argv[2]);
    if((long)msg_len > attrs.mq_msgsize) {
        fprintf(stderr, "Message too long for queue.\n");
        mq_close(queue);
        return 1;
    }

    /* mq_send() — send message to queue
       queue    = queue descriptor
       argv[2]  = message string to send
       strlen() = message length
       0        = priority (0 = lowest priority)

       PRIORITY FEATURE:
       higher number = higher priority
       high priority messages delivered BEFORE low priority ones
       this is impossible with PIPE/FIFO ✅
       example: mq_send(queue, msg, len, 5) = priority 5
                mq_send(queue, msg, len, 1) = priority 1
                receiver gets priority 5 message first ✅ */
    if(mq_send(queue, argv[2], strlen(argv[2]), 0) == -1) {
        perror("mq_send");
        mq_close(queue);
        return 1;
    }

    printf("\nMessage sent successfully: (%s)\n", argv[2]);

    /* mq_close() — close queue descriptor
       queue still EXISTS in /dev/mqueue after this ✅
       another process can still open and use it
       use mq_unlink() to actually delete the queue */
    mq_close(queue);
    return 0;
}

/*
 * OUTPUT:
 * message queue mq_maxmsg=(10), mq_msgsize=(8192)
 * Message sent successfully: (Hello_Test_String)
 *
 * QUEUE NOW CONTAINS:
 * /dev/mqueue/new → [Hello_Test_String] waiting for receiver ✅
 */
/*Output 
Terminal 1
===========
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc msg_q_send.c -lrt -o msg_q_send
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc msg_q_rec.c -lrt -o msg_q_rec
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./msg_q_send /new Hello_Test_String

message queue mq_maxmsg=(10), mq_msgsize=(8192)

Message sent successfully: (Hello_Test_String)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

Terminal 2
===========
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./msg_q_rec /new

Received message in queue = (Hello_Test_String)
Message size received = (17) bytes
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

*/