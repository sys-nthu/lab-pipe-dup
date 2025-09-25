#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    char buf[5] = {0};
    int p[2];

    if (pipe(p) < 0)
        exit(1);

    printf("fd: %d %d\n", p[0], p[1]);

    /* write to pipe */
    write(p[1], "meow", 4);
    close(p[1]);

    /* read from pipe */
    read(p[0], buf, 4);
    printf("%s\n", buf);
    read(p[0], buf, 4);

    return 0;
}