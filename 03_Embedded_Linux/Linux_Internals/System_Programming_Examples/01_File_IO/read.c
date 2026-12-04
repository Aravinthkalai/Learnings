#include <stdlib.h>
#include <stdio.h> 
#include <unistd.h>
#include <fcntl.h> 


int main() 
{ 
  int fd, sz; 
  char buf[20] = {0};
  
  fd = open("input.txt", O_RDONLY); 
  if (fd < 0){
      perror("Error:"); exit(1); 
  } 
  
  sz = read(fd, buf, 10); 
  printf("call 1. fd = %d,  %d bytes read.\n", fd, sz); 
  buf[sz] = '\0'; 
  printf("Read bytes are: \n<%s>\n", buf); 

  printf("\n Note the next set of bytes read from file, it is continuos\n");

  sz = read(fd, buf, 11); 
  printf("call 2. fd = %d,  %d bytes read.\n", fd, sz); 
  buf[sz] = '\0'; 
  printf("Read bytes are:\n<%s>\n", buf); 

  sz = read(fd, buf, 10); 
  printf("call 3. fd = %d,  %d bytes read.\n", fd, sz); 
  if(sz == 0){
      printf("EOF Reached\n");
  }

  close(fd);



} 
