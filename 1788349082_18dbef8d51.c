#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static int instanceCount = 0;
static int *sharedResource = NULL;

int* getInstance() {
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        if (sharedResource == NULL) {
            sharedResource = (int*)malloc(sizeof(int));
            *sharedResource = rand() % 100;
        }
    }
    return sharedResource;
}

void freeInstance() {
    if (sharedResource != NULL) {
        free(sharedResource);
        sharedResource = NULL;
    }
}

int main() {
    srand(time(NULL));
    int* instance = getInstance();
    printf("Shared Resource: %d\n", *instance);
    freeInstance();
    return 0;
}