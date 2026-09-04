#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_NAME "SingletonInstance"

typedef struct Singleton {
    int data;
    struct Singleton *next;
} Singleton;

Singleton *getSingletonInstance() {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton *)malloc(sizeof(Singleton));
        instance[0]->data = rand() % 100;
        instance[0]->next = NULL;
    }
    return instance[0];
}

void destroySingletonInstance() {
    Singleton *instance[MAX_INSTANCES];
    instance[0] = getSingletonInstance();
    free(instance[0]);
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getSingletonInstance();
    printf("Singleton Data: %d\n", singleton->data);
    destroySingletonInstance();
    return 0;
}