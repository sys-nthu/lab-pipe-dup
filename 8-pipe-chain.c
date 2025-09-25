// twopipes.c
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(void) {
    int p1[2]; // cat -> grep
    int p2[2]; // grep -> cut

    if (pipe(p1) < 0) die("pipe(p1)");
    if (pipe(p2) < 0) die("pipe(p2)");

    puts("Getting Niko's score");
    puts("$ cat scores.csv | grep niko | cut -f2 -d','");

    // child 1: cat scores.csv
    pid_t pid1 = fork();
    if (pid1 < 0) die("fork(cat)");
    if (pid1 == 0) {
        if (dup2(p1[1], STDOUT_FILENO) < 0) { perror("dup2(cat)"); _exit(127); }
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        char *const cat_args[] = { "cat", "scores.csv", NULL };
        execvp(cat_args[0], cat_args);
        perror("execvp(cat)"); _exit(127);
    }

    // child 2: grep niko
    pid_t pid2 = fork();
    if (pid2 < 0) die("fork(grep)");
    if (pid2 == 0) {
        if (dup2(p1[0], STDIN_FILENO) < 0) { perror("dup2(grep stdin)"); _exit(127); }
        if (dup2(p2[1], STDOUT_FILENO) < 0) { perror("dup2(grep stdout)"); _exit(127); }
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        char *const grep_args[] = { "grep", "niko", NULL };
        execvp(grep_args[0], grep_args);
        perror("execvp(grep)"); _exit(127);
    }

    // child 3: cut -f2 -d','
    pid_t pid3 = fork();
    if (pid3 < 0) die("fork(cut)");
    if (pid3 == 0) {
        if (dup2(p2[0], STDIN_FILENO) < 0) { perror("dup2(cut stdin)"); _exit(127); }
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        char *const cut_args[] = { "cut", "-f2", "-d,", NULL };
        execvp(cut_args[0], cut_args);
        perror("execvp(cut)"); _exit(127);
    }

    // parent closes all pipe ends
    close(p1[0]); close(p1[1]);
    close(p2[0]); close(p2[1]);

    int status;
    int exit_code = EXIT_SUCCESS;
    if (waitpid(pid1, &status, 0) < 0) { perror("waitpid(cat)"); exit_code = EXIT_FAILURE; }
    if (waitpid(pid2, &status, 0) < 0) { perror("waitpid(grep)"); exit_code = EXIT_FAILURE; }
    if (waitpid(pid3, &status, 0) < 0) { perror("waitpid(cut)"); exit_code = EXIT_FAILURE; }

    return exit_code;
}
