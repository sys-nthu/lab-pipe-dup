// simple_pipe.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fds[2];
    if (pipe(fds) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // ---- Child process ----
        close(fds[1]); // close write end; child only reads

        char buffer[5] = {0};
        ssize_t n = read(fds[0], buffer, 4);
        if (n == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        printf("From parent: %s\n", buffer);
        close(fds[0]);              // done reading
        exit(EXIT_SUCCESS);
    }

    // ---- Parent process ----
    close(fds[0]);                  // close read end; parent only writes

    if (write(fds[1], "meow", 4) == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    close(fds[1]);                  // signal EOF to child
    waitpid(pid, NULL, 0);          // wait for child to finish

    return 0;
}
