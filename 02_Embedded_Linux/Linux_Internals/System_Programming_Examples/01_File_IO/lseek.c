#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int fd;
    off_t position;

    // Open file


    fd = open("example.txt", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Move offset to 5 bytes from beginning
    position = lseek(fd, 5, SEEK_SET);
    printf("Offset after SEEK_SET: %ld\n", position);

    // Move offset 3 bytes forward from current position
    position = lseek(fd, 3, SEEK_CUR);
    printf("Offset after SEEK_CUR: %ld\n", position);

    // Move offset to 2 bytes before end of file
    position = lseek(fd, -2, SEEK_END);
    printf("Offset after SEEK_END: %ld\n", position);

    close(fd);
    return 0;
}
