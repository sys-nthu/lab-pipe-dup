// copy.c
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

static void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void copy(int cat_fd, int dog_fd) {
    char buf[1024];
    for (;;) {
        ssize_t bytesRead = read(cat_fd, buf, sizeof(buf));
        if (bytesRead < 0) {
            if (errno == EINTR) continue; // interrupted → retry
            die("read");
        }
        if (bytesRead == 0) break; // EOF

        size_t bytesWritten = 0;
        while (bytesWritten < (size_t)bytesRead) {
            ssize_t count = write(dog_fd, buf + bytesWritten,
                                  (size_t)bytesRead - bytesWritten);
            if (count < 0) {
                if (errno == EINTR) continue; // retry
                die("write");
            }
            bytesWritten += (size_t)count;
        }
    }
}

int main(int argc, char *argv[]) {
    const char *src = "cats.txt";
    const char *dst = "dogs.txt";

    int cat_fd = open(src, O_RDONLY);
    if (cat_fd < 0) die("open(cats.txt)");

    // Create dog.txt, fail if it already exists
    int dog_fd = open(dst, O_WRONLY | O_CREAT | O_EXCL, 0644);
    if (dog_fd < 0) {
        close(cat_fd);
        die("open(dogs.txt)");
    }

    copy(cat_fd, dog_fd);

    if (close(cat_fd) < 0) die("close(cat_fd)");
    if (close(dog_fd) < 0) die("close(dog_fd)");

    return EXIT_SUCCESS;
}
