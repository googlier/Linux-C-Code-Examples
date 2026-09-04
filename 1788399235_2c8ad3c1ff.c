#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int *data;
    size_t size;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int init = 0;
    if (!init) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(MAX_VALUE * sizeof(int));
        for (size_t i = 0; i < MAX_VALUE; i++) {
            instance->data[i] = rand() % MAX_VALUE;
        }
        instance->size = MAX_VALUE;
        init = 1;
    }
    return instance;
}

void printData() {
    Singleton* instance = getInstance();
    for (size_t i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    printData();
    return 0;
}