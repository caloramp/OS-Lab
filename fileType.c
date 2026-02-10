#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

void *fileType(char *filePath) {
    struct stat fileInfo;
    
    if(stat(filePath, &fileInfo) == -1) {
        perror("File non supportato");
        exit(EXIT_FAILURE);
    } else {
        if(S_ISREG(fileInfo.st_mode)) {
            printf("%s è un file regolare\n", filePath);
        }
        else if(S_ISDIR(fileInfo.st_mode)) {
            printf("%s è una directory\n", filePath);
        }
        else if(S_ISLNK(fileInfo.st_mode)) {
            printf("%s è un soft link\n", filePath);
        }
        else {
            perror("File non supportatoo");
            exit(EXIT_FAILURE);
        }
    }
    
}

int main(int argc, char **argv) {
    fileType(argv[1]);
    exit(EXIT_SUCCESS);
}