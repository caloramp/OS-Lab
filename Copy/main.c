#include <stdio.h>
#include <stdlib.h>
#include <linux/limits.h>
#include <sys/types.h>
#include <libgen.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 2048
#define MODE 0600

int main(int argc, char **argv) {

    for(int i = 1; i < argc-1; i++) {
        int source;
        int dest;
        int size;
        char buffer[BUFFER_SIZE];

        char *sourcePath = argv[i];
        char *destPath = argv[argc-1];

        //Allocazione dinamica della variabile path
        char *path = calloc(PATH_MAX, sizeof(char));
    
        /*
        Inizializzazione della variabile path concatenando la directory 
        di destinazione al nome del file sorgente
        */
        sprintf(path, "%s%s", destPath, basename(sourcePath));

        //Apertura del file sorgente
        if((source = open(sourcePath, O_RDONLY)) == -1) {
            perror(sourcePath);
            exit(EXIT_FAILURE);
        }
        
        //Creazione del file di destinazione
        if((dest = creat(destPath, MODE)) == -1) {
            perror(destPath);
            exit(EXIT_FAILURE);
        }

        //Copia del file
        do {
            //Lettura dal file sorgente al buffer
            if((size = read(source, buffer, BUFFER_SIZE)) == -1) {
                perror("READ");
                exit(EXIT_FAILURE);
            }
            //Scrittura sul file di destinazione
            if(write(dest, buffer, size) == -1) {
                perror("WRITE");
                exit(EXIT_FAILURE);
            }
        } while(size == BUFFER_SIZE);

        //Chiusura del file sorgente
            if(close(source) == -1) {
            perror("Close source");
            exit(EXIT_FAILURE);
        }
        //Chiusura del file destinazione
        if(close(dest) == -1) {
            perror("Close dest");
            exit(EXIT_FAILURE);
        }
    }
}