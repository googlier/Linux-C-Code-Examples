#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

static int instanceCount = 0;
static int* sharedData = NULL;

int* getInstance() {
    if (instanceCount < MAX_INSTANCE) {
        if (sharedData == NULL) {
            sharedData = (int*)malloc(sizeof(int));
            *sharedData = rand() % 100;
        }
        instanceCount++;
    }
    return sharedData;
}

void destroyInstance() {
    if (sharedData != NULL) {
        free(sharedData);
        sharedData = NULL;
    }
    instanceCount = 0;
}

int main() {
    srand(time(NULL));
    int* data = getInstance();
    printf("Random Data: %d\n", *data);
    destroyInstance();
    return 0;
}