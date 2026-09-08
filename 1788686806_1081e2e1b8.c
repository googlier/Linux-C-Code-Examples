#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *sharedData = NULL;

int* getInstance() {
    if (sharedData == NULL) {
        sharedData = (int*)malloc(sizeof(int));
        *sharedData = rand() % 100;
    }
    return sharedData;
}

void freeInstance() {
    free(sharedData);
    sharedData = NULL;
}

int main() {
    srand(time(NULL));

    int* data = getInstance();
    printf("Random number: %d\n", *data);

    freeInstance();

    return 0;
}