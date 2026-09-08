#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* sharedData = NULL;

int* getInstance() {
    if (sharedData == NULL) {
        sharedData = malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedData[i] = rand() % 100;
        }
    }
    return sharedData;
}

void freeInstance() {
    if (sharedData != NULL) {
        free(sharedData);
        sharedData = NULL;
    }
}

int main() {
    srand(time(NULL));
    int* data = getInstance();

    printf("Random Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    freeInstance();

    return 0;
}