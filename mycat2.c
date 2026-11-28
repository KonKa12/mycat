#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main( int argc, char *argv[]) {
    if ( argc < 2 ) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }
    int status =0;
    for (int i =1 ;i < argc;i++) {
        int has = open(argv[i], O_RDONLY); 
        if ( has == -1) {
            perror(argv[i]);
            status = 1;
            continue;
        }
        char box[64];
        ssize_t got;
        while ( (got = read(has, box, sizeof box)) > 0) {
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
    }
    return status;
}