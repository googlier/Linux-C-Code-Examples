#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance_count++;
    }

    return instance;
}

void setValue(Singleton* instance, int value) {
    if (instance) {
        instance->value = value;
    }
}

int getValue(Singleton* instance) {
    if (instance) {
        return instance->value;
    }
    return -1;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Initial Value: %d\n", getValue(singleton));

    setValue(singleton, 42);
    printf("Updated Value: %d\n", getValue(singleton));

    free(singleton);

    return 0;
}