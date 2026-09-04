#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;
int count = 0;

Singleton* getInstance() {
    if (count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);

    freeInstance();

    return 0;
}