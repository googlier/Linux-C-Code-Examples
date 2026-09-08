#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        instance->data = rand() % 100;
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance->instance[i] = instance;
        }
    }
    return instance;
}

void printData() {
    Singleton *s = getInstance();
    printf("Data: %d\n", s->data);
}

int main() {
    srand(time(NULL));
    printData();
    printData();
    return 0;
}