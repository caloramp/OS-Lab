#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define DISTANZA_GARA 1000 // Distanza da percorrere
#define VELOCITA_CORRIERE1 10 // Velocità del primo corriere (unità di distanza al secondo)
#define VELOCITA_CORRIERE2 15 // Velocità del secondo corriere (unità di distanza al secondo)

typedef struct {
    char *nome;
    int velocita;
    int distanza;
    int stato;
} Corriere;

void *simulaCorsa(void *args) {
    Corriere *corriere = (Corriere *)args;
    while(corriere->distanza > 0) {        
        printf("%s distanza rimanente: %d\n", corriere->nome, corriere->distanza);

        sleep(1);

        corriere->distanza -= corriere->velocita;
    }
    corriere->stato = 1;
    pthread_exit(NULL);
}

int main() {
    Corriere corriere1 = {"corriere1", VELOCITA_CORRIERE1, DISTANZA_GARA, 0};
    Corriere corriere2 = {"corriere2", VELOCITA_CORRIERE2, DISTANZA_GARA, 0};

    pthread_t threadCorriere1, threadCorriere2;
    pthread_create(&threadCorriere1, NULL, simulaCorsa, (void *)&corriere1);
    pthread_create(&threadCorriere2, NULL, simulaCorsa, (void *)&corriere2);

    pthread_join(threadCorriere1, NULL);
    pthread_join(threadCorriere2, NULL);

    if (corriere1.stato == 1 && corriere2.stato == 1) {
        printf("La gara è finita in pareggio!\n");
    } else if (corriere1.stato == 1) {
        printf("%s ha vinto!\n", corriere1.nome);
    } else {
        printf("%s ha vinto!\n", corriere2.nome);
    }
}
