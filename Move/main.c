#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <libgen.h>
#include <linux/limits.h>

#define BUFFER_SIZE 2048
#define MODE 0600

int main(int argc, char **argv) {
    char *sourcePath = argv[1];
    char *destPath = argv[2];

    int source;
    int dest;
    int size;
    char path[PATH_MAX];
    char buffer[BUFFER_SIZE];

    //Apertura del file da spostare
    if((source = open(sourcePath, O_RDONLY)) == -1) {
        perror(sourcePath);
        exit(EXIT_FAILURE);
    }

    //Creazione del file a destinazione
    if((dest = creat(destPath, MODE)) == -1) {
        perror(destPath);
        exit(EXIT_FAILURE);
    }

    sprintf(path, "%s_mv", basename(sourcePath));

    //Copia del file
    do {
        if((size = read(source, buffer, BUFFER_SIZE)) == -1) {
            perror("READ");
            exit(EXIT_FAILURE);
        }
        if(write(dest, buffer, size) == -1) {
            perror("WRITE");
            exit(EXIT_FAILURE);
        }
    } while(size == BUFFER_SIZE);

    if(remove(sourcePath) == -1) {
        perror("REMOVE");
        exit(EXIT_FAILURE);
    }
}