#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static int* instance = NULL;

int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if(instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Programming Problem: Generate a random number and print it
int main() {
    srand(time(NULL));
    int* randomNumber = getInstance();
    printf("Random Number: %d\n", *randomNumber);
    freeInstance();
    return 0;
}