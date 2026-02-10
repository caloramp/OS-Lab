#include <stdio.h>
#include <stdlib.h>
#include <libgen.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define BUFFER_SIZE 2048

int main(int argc, char **argv) {
    struct stat src_statbuf, dst_statbuf;
    int source_descriptor, dest_descriptor, size;
    char buffer[BUFFER_SIZE];
    char *dst_dir;

    if(argc != 3) {
        fprintf(stderr, "Usage: %s <file-esistente> <nuovo-nome-e-o-posizione>", argv[0]);
        exit(EXIT_FAILURE);
    }

    if(lstat(argv[1], &src_statbuf) == -1) {
        perror(argv[1]);
        exit(EXIT_FAILURE);
    }

    //Determina il tipo di oggetto da spostare
    switch(src_statbuf.st_mode & __S_IFMT) {
        case __S_IFLNK: //E' un link simbolico
            if((size = readlink(argv[1], buffer, BUFFER_SIZE)) == -1) {
                perror(argv[1]);
                exit(EXIT_FAILURE);
            }
            buffer[size] = '\0';
            //Crea un soft link con lo stesso pathname
            if(symlink(buffer, argv[2]) == -1) {
                perror(argv[2]);
                exit(EXIT_FAILURE);
            }
            break;
        case __S_IFREG:
            /* Estrae dalla destinazione la directory padre:
               ne crea una copia perchè dirname potrebbe modificare la stringa */
            strncpy(buffer, argv[2], BUFFER_SIZE);
            dst_dir = dirname(buffer);
            if(stat(dst_dir, &dst_statbuf) == -1) {
                perror(dst_dir);
                exit(EXIT_FAILURE);
            }

            //Controlla che si tratti effettivamente di una directory
            if(!S_ISDIR(dst_statbuf.st_mode)) {
                fprintf(stderr, "Il percorso '%s' non sembra essere una directory!\n", dst_dir);
                exit(EXIT_FAILURE);
            }

            /* Cerca di capire se la sorgente e la directory di destinazione sono sullo stesso file-system;
               in alternativa si poteva tentare la creazione dell'hard link e verificare la condizione 
               (errno == EXDEV) in caso di errore
            */
            if(src_statbuf.st_dev == dst_statbuf.st_dev) { //Se si trovano sullo stesso file system
                printf("Stesso file-system\n");
                //Allora creo un hard link a partire dal file esistente
                if(link(argv[1], argv[2]) == -1) {
                    perror(argv[2]);
                    exit(EXIT_FAILURE);
                }
            }
            else { //Se si trovano su file system differenti [Quindi non posso usare gli hard link]
                printf("File system differenti\n");
                //Allora creo una copia del file sorgente sulla destinazione
                if((source_descriptor = open(argv[1], O_RDONLY)) == -1) {
                    perror(argv[1]);
                    exit(EXIT_FAILURE);
                }
                if((dest_descriptor = creat(argv[2], (src_statbuf.st_mode & 0777))) == -1) {
                    perror(argv[2]);
                    exit(EXIT_FAILURE);
                }

                do {
                    if((size = read(source_descriptor, buffer, BUFFER_SIZE)) == -1) {
                        perror(argv[1]);
                        exit(EXIT_FAILURE);
                    }
                    if(write(dest_descriptor, buffer, size) == -1) {
                        perror(argv[2]);
                        exit(EXIT_FAILURE);
                    }
                } while(size == BUFFER_SIZE);
                close(source_descriptor);
                close(dest_descriptor);
            }
            break;
        default:
            fprintf(stderr, "Tipo di oggetto non supportato!\n");
            exit(EXIT_FAILURE);
    }
    //Rimuovo l'oggetto sorgente
    if(unlink(argv[1]) == -1) {
        perror(argv[1]);
        exit(EXIT_FAILURE);
    }

    exit(EXIT_SUCCESS);
}