#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

int main(void) {
    // Open cats.txt for append, create if it doesn’t exist
    int fd = open("cats.txt", O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Redirect stdout (fd=1) to fd
    if (dup2(fd, STDOUT_FILENO) < 0) {
        perror("dup2");
        close(fd);
        return 1;
    }

    // We don’t need fd anymore; stdout is now the file
    close(fd);

    // This goes into cats.txt
    printf("cat 3\n");

    return 0;
}
