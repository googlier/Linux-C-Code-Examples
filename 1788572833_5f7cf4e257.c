#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static FILE* instance = NULL;

FILE* getInstance() {
    if(instance == NULL) {
        instance = fopen("random_file.txt", "w+");
        if(instance == NULL) {
            printf("Failed to open file\n");
            exit(EXIT_FAILURE);
        }
    }
    return instance;
}

void releaseInstance() {
    if(instance != NULL) {
        fclose(instance);
        instance = NULL;
    }
}

void writeRandomNumber(int num) {
    FILE* file = getInstance();
    fprintf(file, "%d\n", num);
    releaseInstance();
}

int readRandomNumber() {
    FILE* file = getInstance();
    int num;
    fscanf(file, "%d", &num);
    releaseInstance();
    return num;
}

int main() {
    srand(time(0));
    int randomNum = rand() % MAX;
    writeRandomNumber(randomNum);
    int readNum = readRandomNumber();
    printf("Random Number: %d\n", readNum);
    return 0;
}