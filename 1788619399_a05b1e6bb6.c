#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance() {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = rand() % 100;
    }
    return instance[0];
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}