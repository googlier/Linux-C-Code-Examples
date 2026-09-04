#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int value;
    int inUse;
} Singleton;

Singleton *instances[MAX_OBJECTS];

Singleton* getInstance(int value) {
    for(int i = 0; i < MAX_OBJECTS; i++) {
        if(instances[i] == NULL) {
            instances[i] = (Singleton*)malloc(sizeof(Singleton));
            instances[i]->value = value;
            instances[i]->inUse = 1;
            return instances[i];
        }
    }
    return NULL;
}

void freeInstance(Singleton* instance) {
    for(int i = 0; i < MAX_OBJECTS; i++) {
        if(instances[i] == instance) {
            instances[i]->inUse = 0;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton *singleton = getInstance(randomValue);
    if(singleton != NULL) {
        printf("Singleton value: %d\n", singleton->value);
        freeInstance(singleton);
    } else {
        printf("Failed to get Singleton instance\n");
    }

    return 0;
}