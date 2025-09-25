#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void die(const char *msg) { perror(msg); exit(EXIT_FAILURE); }

int main(void) {
    // Create with rw for owner, r for group/others; final perms are (0644 & ~umask)
    int fd = open("cats.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) die("open(cats.txt)");

    // Safer/clearer than close+dup: put fd directly onto stdout (fd=1)
    if (dup2(fd, STDOUT_FILENO) < 0) die("dup2 -> stdout");

    // We can close the original now; stdout holds the open file description
    if (close(fd) < 0) die("close(fd)");

    // Both write(1,...) and printf(...) now go to cats.txt
    if (write(STDOUT_FILENO, "cat 1\n", 6) < 0) die("write");
    printf("cat 2\n");

    return 0;
}
