/* Simple code to demonstrate GDB features*/

#include <stdio.h>

int add(int a, int b) {
    int result = a + b;
    return result;
}

int diff(int a, int b){
    int result = a - b;
    return result;
}

int main() {
    int x = 5, y = 10;
    int sum = add(x, y);
    printf("Sum = %d\n", sum);
    int dif = diff(200,20);
    printf("diff of 200 and 20 is %d\n",dif);
    return 0;
}
/*Ouput
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc -g 1_gdb_example.c -o 1_gdb_example
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gdb  ./1_gdb_example 
GNU gdb (Ubuntu 15.0.50.20240403-0ubuntu1) 15.0.50.20240403-git
Copyright (C) 2024 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
Type "show copying" and "show warranty" for details.
This GDB was configured as "x86_64-linux-gnu".
Type "show configuration" for configuration details.
For bug reporting instructions, please see:
<https://www.gnu.org/software/gdb/bugs/>.
Find the GDB manual and other documentation resources online at:
    <http://www.gnu.org/software/gdb/documentation/>.
--Type <RET> for more, q to quit, c to continue without paging--c

For help, type "help".
Type "apropos word" to search for commands related to "word"...
Reading symbols from ./1_gdb_example...
(gdb) run
Starting program: /home/vboxuser/Desktop/sys_prog_code/1_gdb_example 

This GDB supports auto-downloading debuginfo from the following URLs:
  <https://debuginfod.ubuntu.com>
Enable debuginfod for this session? (y or [n]) y
Debuginfod has been enabled.
To make this setting permanent, add 'set debuginfod enabled on' to .gdbinit.
Downloading separate debug info for system-supplied DSO at 0x7ffff7fc3000
[                   ###                                                                                                                                      ]^CCancelling download of separate debug info for system-supplied DSO at 0x7ffff7fc3000...
[Thread debugging using libthread_db enabled]                                                                                                                   
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".
Sum = 15
diff of 200 and 20 is 180
[Inferior 1 (process 7181) exited normally]
(gdb) quit
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gdb  ./1_gdb_example 
GNU gdb (Ubuntu 15.0.50.20240403-0ubuntu1) 15.0.50.20240403-git
Copyright (C) 2024 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
Type "show copying" and "show warranty" for details.
This GDB was configured as "x86_64-linux-gnu".
Type "show configuration" for configuration details.
For bug reporting instructions, please see:
<https://www.gnu.org/software/gdb/bugs/>.
Find the GDB manual and other documentation resources online at:
    <http://www.gnu.org/software/gdb/documentation/>.
--Type <RET> for more, q to quit, c to continue without paging--c

For help, type "help".
Type "apropos word" to search for commands related to "word"...
Reading symbols from ./1_gdb_example...
(gdb) run
Starting program: /home/vboxuser/Desktop/sys_prog_code/1_gdb_example 

This GDB supports auto-downloading debuginfo from the following URLs:
  <https://debuginfod.ubuntu.com>
Enable debuginfod for this session? (y or [n]) n
Debuginfod has been disabled.
To make this setting permanent, add 'set debuginfod enabled off' to .gdbinit.
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".
Sum = 15
diff of 200 and 20 is 180
[Inferior 1 (process 7316) exited normally]
(gdb) break main
Breakpoint 1 at 0x55555555518f: file 1_gdb_example.c, line 16.
(gdb) run
Starting program: /home/vboxuser/Desktop/sys_prog_code/1_gdb_example 
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, main () at 1_gdb_example.c:16
16          int x = 5, y = 10;
(gdb) c
Continuing.
Sum = 15
diff of 200 and 20 is 180
[Inferior 1 (process 7381) exited normally]
(gdb) break main
Note: breakpoint 1 also set at pc 0x55555555518f.
Breakpoint 2 at 0x55555555518f: file 1_gdb_example.c, line 16.
(gdb) break add
Breakpoint 3 at 0x555555555157: file 1_gdb_example.c, line 6.
(gdb) r
Starting program: /home/vboxuser/Desktop/sys_prog_code/1_gdb_example 
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".

Breakpoint 1, main () at 1_gdb_example.c:16
16          int x = 5, y = 10;
(gdb) r
The program being debugged has been started already.
Start it from the beginning? (y or n) n
Program not restarted.
(gdb) c
Continuing.

Breakpoint 3, add (a=5, b=10) at 1_gdb_example.c:6
6           int result = a + b;
(gdb) n
7           return result;
(gdb) print result
$1 = 15
(gdb) n
8       }
(gdb) n
main () at 1_gdb_example.c:18
18          printf("Sum = %d\n", sum);
(gdb) n
Sum = 15
19          int dif = diff(200,20);
(gdb) step
diff (a=200, b=20) at 1_gdb_example.c:11
11          int result = a - b;
(gdb) break 20
Breakpoint 4 at 0x5555555551da: file 1_gdb_example.c, line 20.
(gdb) delete 1
(gdb) ib
Undefined command: "ib".  Try "help".
(gdb) i b
Num     Type           Disp Enb Address            What
2       breakpoint     keep y   0x000055555555518f in main at 1_gdb_example.c:16
        breakpoint already hit 1 time
3       breakpoint     keep y   0x0000555555555157 in add at 1_gdb_example.c:6
        breakpoint already hit 1 time
4       breakpoint     keep y   0x00005555555551da in main at 1_gdb_example.c:20
(gdb) delete 2
(gdb) delete 6
No breakpoint number 6.
(gdb) i b
Num     Type           Disp Enb Address            What
3       breakpoint     keep y   0x0000555555555157 in add at 1_gdb_example.c:6
        breakpoint already hit 1 time
4       breakpoint     keep y   0x00005555555551da in main at 1_gdb_example.c:20
(gdb) delete 3
(gdb) i b
Num     Type           Disp Enb Address            What
4       breakpoint     keep y   0x00005555555551da in main at 1_gdb_example.c:20
(gdb) c
Continuing.

Breakpoint 4, main () at 1_gdb_example.c:20
20          printf("diff of 200 and 20 is %d\n",dif);
(gdb) c
Continuing.
diff of 200 and 20 is 180
[Inferior 1 (process 7470) exited normally]
(gdb) r
Starting program: /home/vboxuser/Desktop/sys_prog_code/1_gdb_example 
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".
Sum = 15

Breakpoint 4, main () at 1_gdb_example.c:20
20          printf("diff of 200 and 20 is %d\n",dif);
(gdb) c
Continuing.
diff of 200 and 20 is 180
[Inferior 1 (process 8197) exited normally]
(gdb) break 1_gdb_example.c:19
Breakpoint 5 at 0x5555555551c8: file 1_gdb_example.c, line 19.
(gdb) i b
Num     Type           Disp Enb Address            What
4       breakpoint     keep y   0x00005555555551da in main at 1_gdb_example.c:20
        breakpoint already hit 1 time
5       breakpoint     keep y   0x00005555555551c8 in main at 1_gdb_example.c:19
(gdb) c
The program is not being run.
(gdb) r
Starting program: /home/vboxuser/Desktop/sys_prog_code/1_gdb_example 
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".
Sum = 15

Breakpoint 5, main () at 1_gdb_example.c:19
19          int dif = diff(200,20);
(gdb) c
Continuing.

Breakpoint 4, main () at 1_gdb_example.c:20
20          printf("diff of 200 and 20 is %d\n",dif);
(gdb) c
Continuing.
diff of 200 and 20 is 180
[Inferior 1 (process 8384) exited normally]
(gdb) 
*/
