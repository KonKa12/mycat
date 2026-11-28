#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main( int argc, char *argv[]) {
    if ( argc != 2 ) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }
    int has = open(argv[1], O_RDONLY); 
    if ( has == -1) {
        perror(argv[1]);
        return 1;
    }
    char box[64];
    ssize_t got;
    while ( (got = read(has, box, sizeof box)) > 0) {
        write(1, box, got);
        if ( write(1, box, got) == -1) {
            perror("write");
            close(has);
            return 1;
        }
    }
    if ( got == -1) {
        perror("read");
        close(has); //ticket
        return 1;
    }
    close(has);
    return 0;
}