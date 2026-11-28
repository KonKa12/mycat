
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }
    int ticket = open(argv[1], O_RDONLY);
    if (ticket == -1) {
        perror(argv[1]);
        return 1;
    }
    char box[64];
    ssize_t got;
    while (( got = read(ticket, box, sizeof box)) > 0) {
        write(1,box,got);
    }
    if ( got == -1) {
	    perror("read");
        close(ticket);
        return 1;
    }
    close(ticket);
    return 0;
}

