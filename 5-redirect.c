// redirect.c
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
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

/*
 * Executes the command: grep "niko" < scores > out
 */
int main(void) {
    const char *in_path = "scores.csv";
    const char *out_path = "out.txt";
    int in_fd = -1, out_fd = -1;

    // open input and output files
    in_fd = open(in_path, O_RDONLY);
    if (in_fd < 0) die("open(scores.csv)");

    out_fd = open(out_path, O_WRONLY | O_TRUNC | O_CREAT, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP);
    if (out_fd < 0) die("open(out.txt)");

    puts("Running: grep niko < scores.csv > out.txt");

    // redirect stdin/stdout
    if (dup2(in_fd, STDIN_FILENO) < 0) die("dup2(in_fd -> stdin)");
    if (dup2(out_fd, STDOUT_FILENO) < 0) die("dup2(out_fd -> stdout)");

    // close originals (now duplicated)
    if (close(in_fd) < 0) die("close(in_fd)");
    if (close(out_fd) < 0) die("close(out_fd)");

    // exec grep "niko"
    char *const grep_args[] = { "grep", "niko", NULL };
    execvp(grep_args[0], grep_args);

    // exec only returns on error
    die("execvp(grep)");
}
