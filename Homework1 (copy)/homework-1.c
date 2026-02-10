#include <stdio.h>
#include <stdlib.h>
#include <linux/limits.h>
#include <libgen.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 2048
#define MODE 0600 //Indica i permessi

//Creazione del percorso di destinazione del file
char *create_dest_path(char *source, char *dest) {
    /* La costante PATH_MAX rappresenta la lunghezza massima in caratteri
       di un percorso di un file su un sistema POSIX */

    //Allocazione dinamica della memoria per la stringa del percorso 
    char *path = calloc(PATH_MAX, sizeof(char));

    /* Costruzione del percorso concatenando la directory di destinazione e il 
       nome del file sorgente */
    sprintf(path, "%s%s", dest, basename(source));

    return path;
}
//Copia del file
void copy(char *source, char *dest) {
    int source_descriptor, dest_descriptor, size;
    char buffer[BUFFER_SIZE];

    //Apertura del file sorgente in sola lettura
    if((source_descriptor = open(source, O_RDONLY)) == -1) {
        perror(source);
        exit(EXIT_FAILURE);
    }

    //Creazione del percorso di destinazione
    char *path = create_dest_path(source, dest);

    //Apertura del file di destinazione in modalità scrittura (creazione se già non esiste)
    if((dest_descriptor = creat(path, MODE)) == -1) {
        perror(path);
        exit(EXIT_FAILURE);
    }

    //Copia del file
    do {
        //Lettura dal file sorgente al buffer
        if((size = read(source_descriptor, buffer, BUFFER_SIZE)) == -1) {
            perror("READ");
            exit(EXIT_FAILURE);
        }

        //Scrittura dal buffer al file di destinazione
        if(write(dest_descriptor, buffer, size) == -1) {
            perror("WRITE");
            exit(EXIT_FAILURE);
        }
    } while(size == BUFFER_SIZE); //Finchè il buffer non è completamente riempito

    //Liberazione della memoria allocata per il path
    free(path);

    //Chiusura file sorgente
    if(close(source_descriptor) == -1) {
        perror("CLOSE SOURCE FILE");
        exit(EXIT_FAILURE);
    }

    //Chiusura file destinazione
    if(close(dest_descriptor) == -1) {
        perror("CLOSE DESTINATION FILE");
        exit(EXIT_FAILURE);
    }
}


int main(int argc, char **argv) {
    //Verifica del numero di argomenti
    if(argc < 3) {
        printf("Usage: %s <file-1> [file-2] ... [file-n] <dest-dir>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    //Copia di ogni file specificato nella directory di destinazione
    for(int i = 1; i < argc-1; i++) {
        copy(argv[i], argv[argc-1]);
    }

    exit(EXIT_SUCCESS);
}