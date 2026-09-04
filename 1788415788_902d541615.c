#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
    int* data;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->data = (int*)malloc(MAX_VALUE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < MAX_VALUE; i++) {
            instance->data[i] = rand() % 100;
        }
    }
    return instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int* getData(Singleton* instance) {
    return instance->data;
}

int main() {
    Singleton* instance = getSingletonInstance();
    setValue(instance, 42);
    printf("Value: %d\n", getValue(instance));

    int* data = getData(instance);
    for (int i = 0; i < MAX_VALUE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(instance->data);
    free(instance);

    return 0;
}