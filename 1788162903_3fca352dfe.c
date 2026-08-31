#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
static int *instance = NULL;
int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

int main() {
    srand(time(0));
    int *data = getInstance();
    printf("Random number: %d\n", *data);
    freeInstance();
    return 0;
}