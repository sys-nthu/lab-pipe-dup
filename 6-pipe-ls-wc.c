#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    int pfd[2];
    pipe(pfd);

    pid_t pid1 = fork();
    if(pid1 == 0) {
        close(pfd[0]);
        dup2(pfd[1], 1);
        close(pfd[1]);

        execlp("ls", "ls", "-l", (char *) NULL);
    }

    pid_t pid2 = fork();
    if(pid2 == 0) {
        close(pfd[1]);
        dup2(pfd[0], 0);
        close(pfd[0]);

        execlp("wc", "wc", "-l", (char *) NULL);
    }
     
    close(pfd[0]);
    close(pfd[1]);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    exit(EXIT_SUCCESS);
}