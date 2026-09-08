#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
    int initialized;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    static int count = 0;

    if (instance == NULL) {
        if (count < MAX_INSTANCES) {
            instance = (Singleton *)malloc(sizeof(Singleton));
            instance->data = NULL;
            instance->size = 0;
            instance->capacity = 0;
            instance->initialized = 0;
            count++;
        }
    }

    return instance;
}

void addData(Singleton *singleton, int value) {
    if (!singleton->initialized) {
        singleton->data = (int *)malloc(sizeof(int));
        singleton->size = 1;
        singleton->capacity = 1;
        singleton->initialized = 1;
    } else {
        if (singleton->size >= singleton->capacity) {
            singleton->capacity *= 2;
            singleton->data = (int *)realloc(singleton->data, singleton->capacity * sizeof(int));
        }
        singleton->data[singleton->size++] = value;
    }
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();

    for (int i = 0; i < 10; i++) {
        addData(singleton, rand() % 100);
    }

    printf("Data in Singleton: ");
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    free(singleton->data);
    free(singleton);

    return 0;
}