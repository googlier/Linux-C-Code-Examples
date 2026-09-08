#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* singletonInstances[MAX_INSTANCES] = {NULL};

Singleton* getInstance(int value) {
    if (singletonInstances[0] == NULL) {
        singletonInstances[0] = (Singleton*)malloc(sizeof(Singleton));
        singletonInstances[0]->value = value;
    }
    return singletonInstances[0];
}

void destroyInstance() {
    if (singletonInstances[0] != NULL) {
        free(singletonInstances[0]);
        singletonInstances[0] = NULL;
    }
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    
    Singleton* instance = getInstance(randomValue);
    printf("Random value stored in Singleton: %d\n", instance->value);
    
    destroyInstance();
    return 0;
}