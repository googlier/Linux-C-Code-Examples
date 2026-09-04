#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;
int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    freeInstance();

    return 0;
}