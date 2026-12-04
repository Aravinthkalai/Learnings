#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void display_message(int s) {
     printf("Generated SIGALARM\n" );
     

    //  signal(SIGALRM, SIG_IGN);
     signal(SIGALRM, SIG_DFL);

     alarm(2);    //for every second
}

int main(void) {
    /* Register the SIGALRM signal with its signal 
       handler callback function */
    signal(SIGALRM, display_message);
    /* Whenever alarm() is called with a value,
    it waits for the specified number of seconds and then triggers
    the signal handler. Since we are setting a 2-second timer again
    inside the handler, the callback function will continue to be
    triggered at 2-second intervals. */
    alarm(2);

    while (1);

}

/*Output 1  
Disable these two lines
    signal(SIGALRM, SIG_IGN);
    signal(SIGALRM, SIG_DFL);
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 4_alarm.c -o 4_alarm
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./4_alarm 
Generated SIGALARM
Generated SIGALARM
Generated SIGALARM
^C
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/

/*Output 2 
Enable only this line signal(SIGALRM, SIG_IGN);
Eventhough we again setting alarm(2)--> it will
ignore the signal due to SIG_IGN

vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc 4_alarm.c -o 4_alarm
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./4_alarm 
Generated SIGALARM
^C
*/

/*Output 3
Enable only this line --> signal(SIGALRM, SIG_DFL);
Since we provided default handler after the first 
time it prints "Alarm clock" messsage and exits 
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./4_alarm 
Generated SIGALARM
Alarm clock
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/