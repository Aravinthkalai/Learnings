/*
Demo to use execv()
*/

#include<stdio.h> 
#include<stdlib.h> 
#include<unistd.h> 
int main() 
{ 
        printf("\n Main program p1.c\n");
        //A null terminated array of character  pointers 
        char *args[]={"arg1","arg2","arg3",NULL};
        execv("./p2",args); 
      
        printf("\nThis line is not printed\n"); 
      
    return 0; 
} 

/*Output
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc execv_p1.c -o execv_p1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc execv_p2.c -o execv_p2
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./execv_p1 

 Main program p1.c
I am new program called by execl(), my pid is (4580) 

 argv[0] = (arg1)

 argv[1] = (arg2)

 argv[2] = (arg3)
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 
*/