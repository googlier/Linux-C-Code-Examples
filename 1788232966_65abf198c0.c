#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    size_t size;
} Singleton;

static Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = NULL;
        instance->size = 0;
    }
    return instance;
}

void setData(Singleton *s, int *data, size_t size) {
    s->data = (int*)realloc(s->data, size * sizeof(int));
    memcpy(s->data, data, size * sizeof(int));
    s->size = size;
}

void printData(Singleton *s) {
    for (size_t i = 0; i < s->size; i++) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();

    int size = rand() % 10 + 1;
    int *data = (int*)malloc(size * sizeof(int));

    for (size_t i = 0; i < size; i++) {
        data[i] = rand() % 100;
    }

    setData(singleton, data, size);

    printData(singleton);

    free(data);

    return 0;
}