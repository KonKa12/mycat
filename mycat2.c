#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

static int copy_fd(int fd);


int main( int argc, char *argv[]) {
    if ( argc == 1) {
        if ( copy_fd(0) == -1) {
            return 1;
        }
        return 0;
    }
    int status =0;
    for (int i =1 ;i < argc;i++) {
        int has = open(argv[i], O_RDONLY); 
        if ( has == -1) {
            perror(argv[i]);
            status = 1;
            continue;
        }
        if ( copy_fd(has) == -1) {
            status = 1;
        }
        close(has);
    }
    return status;
}

static int copy_fd(int fd) {
    char box[64];
    ssize_t got;
    while ( (got = read(fd, box, sizeof box)) > 0) {
        if ( write(1, box, got) == -1) {
            perror("write");
            return -1;
        }
    }
    if ( got == -1) {
        perror("read");
        return -1;
    }
    return 0;
}
