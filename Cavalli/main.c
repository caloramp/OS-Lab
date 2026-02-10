#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

typedef struct {
    int r;
    char c;
} param;

void *cavallo(void *arg) {
    param *par = (param *)arg;
    int rg = par->r;
    char ch = par->c;

    rg = par->r++;
    ch = par->c++;

    for(int cl = 0; cl < 30; cl++) {
        printf("\033[%d;%dH%c", rg, cl, ch);
        fflush(stdout);
        sleep(rand()%2);
    }


    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    pthread_t t[20];
    param *p;
    p = malloc(sizeof(param));
    p->r = 1;
    p->c = 'A';
    for(int i = 0; i < 20; i++) {
        pthread_create(&t[i], NULL, cavallo, p);
    }
    for(int i = 0; i < 20; i++) {
        pthread_join(t[i], NULL);
    }

    return 0;
}