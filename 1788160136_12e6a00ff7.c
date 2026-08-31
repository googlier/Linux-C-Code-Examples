#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int value;
    int *data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(MAX * sizeof(int));
        srand(time(NULL));
        for(int i = 0; i < MAX; i++) {
            instance->data[i] = rand() % 100;
        }
        instance->value = instance->data[0];
    }
    return instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

void cleanup(Singleton* instance) {
    free(instance->data);
    free(instance);
}

int main() {
    Singleton* instance = getInstance();
    printf("Initial value: %d\n", getValue(instance));

    setValue(instance, 42);
    printf("New value: %d\n", getValue(instance));

    cleanup(instance);
    return 0;
}