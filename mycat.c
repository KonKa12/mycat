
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
    ssize_t got  =  read(ticket, box, sizeof box);
    printf("bytes read: %zd\n", got);
    if ( got == -1) {
	    perror("read");
        close(ticket);
        return 1;
    }
    printf("ticket number: %d\n", ticket);
    close(ticket);
    return 0;
}

