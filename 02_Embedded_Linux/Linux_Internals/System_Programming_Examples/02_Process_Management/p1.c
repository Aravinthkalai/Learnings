#include<stdio.h> 
#include<stdlib.h> 
#include<unistd.h> 
int main() 
{ 
        printf("\n I am main process pid = (%d)\n",getpid());
        execl("./p2","arg1","arg2","arg3",NULL); 
    // Since all the virtual memory of this process is replaced by execl 
    // the below line won't execute
        printf("This line will not be printed... "); 
      
    return 0; 
} 
