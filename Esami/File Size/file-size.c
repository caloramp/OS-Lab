#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <linux/limits.h>
#include <unistd.h>
#include <sys/stat.h>
#include <pthread.h>
#include <stdbool.h>

#define QUEUE_CAPACITY 10

//Struttura dati condivisa per il main thread ed il thread stat
typedef struct {
    char pathFile[PATH_MAX];
    unsigned long size;
    bool done;

    //Strumenti per la sincronizzazione
    sem_t sem_r, sem_w;
} stat_pair;

//struttura dati condivisa per i thread dir ed il thread stat
typedef struct {
    char pathFiles[QUEUE_CAPACITY][PATH_MAX];
    char index_in, index_out; //Indici per inserimento ed estrazione dei dati
    unsigned long done; //Campo per segnalare la fine dei lavori
    unsigned long size; //Numero di elementi presenti nella coda

    //Strumenti per la sincronizzazione e la mutua esclusione
    pthread_mutex_t lock;
    sem_t full, empty;
} shared;

typedef struct {
    //Dati privati
    pthread_t tid;
    unsigned long thread_n;
    char *path_dir; //Path della directory da analizzare

    //Dati condivisi
    shared *sh;
    stat_pair *sp;
} thread_data;


int main(int argc, char **argv) {
    int N = argc;
    pthread_t DIR_threads[argc-1], stat;

}