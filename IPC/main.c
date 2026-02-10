#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <linux/limits.h>
#include <fcntl.h>
#include <string.h>

#define BUFFER_SIZE 2048

typedef struct {
    int fd;
    char filePath[PATH_MAX];
} SharedArea;

typedef struct {
    //Dati privati del thread
    pthread_t tid;
    int threadNo;

    //Dati condivisti tra i thread
    SharedArea *sharedArea;
} ThreadData;

void *t1Function(void *arg) {
    ThreadData *threadData = (ThreadData *)arg;

    int size;
    char buffer[BUFFER_SIZE];

    if((threadData->sharedArea->fd = open(threadData->sharedArea->filePath, O_RDONLY)) == -1) {
        perror("OPEN");
        exit(EXIT_FAILURE);
    }
    while ((size = read(threadData->sharedArea->fd, buffer, BUFFER_SIZE)) > 0);

    printf("[t%d] %s\n", threadData->threadNo, buffer);

    pthread_exit(NULL);
}

//Funzione che inizializza l'area condivisa tra i threads 
SharedArea *initSharedArea(char path[PATH_MAX]) {
    SharedArea *sharedArea = malloc(sizeof(SharedArea));
    strncpy(sharedArea->filePath, path, PATH_MAX);

    return sharedArea;
}

int main(int argc, char **argv) {
    if(argc != 2) {
        printf("Usage: %s <file.txt>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    //Dichiarazione delle strutture dati per i threads
    ThreadData threadData[2];

    //Inizializzazione dell'area condivisa dai threads
    SharedArea *sharedArea = initSharedArea(argv[1]);

    //Inizializzazione delle strutture dati per i threads
    for(int i = 0; i < 2; i++) {
        threadData[i].threadNo = i;
        printf("%d\n", threadData[i].threadNo);
        threadData[i].sharedArea = sharedArea;
    }

    //Creazione dei threads
    for(int i = 0; i < 2; i++) {
        pthread_create(&threadData[i].tid, NULL, t1Function, &threadData[i]);
    }

    for(int i = 0; i < 2; i++) {
        pthread_join(threadData[i].tid, NULL);
    }

    exit(EXIT_SUCCESS);
}
