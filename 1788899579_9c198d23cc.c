#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getInstance() {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = rand() % 100;
        instance[0]->count = 1;
    } else {
        instance[0]->count++;
    }
    return instance[0];
}

void freeInstance() {
    if (instance[0] != NULL) {
        free(instance[0]);
        instance[0] = NULL;
    }
}

void displayData() {
    Singleton* s = getInstance();
    printf("Data: %d, Count: %d\n", s->data, s->count);
}

int main() {
    srand(time(0));
    displayData();
    displayData();
    freeInstance();
    return 0;
}