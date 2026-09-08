#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;
    if (instance == NULL && count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
            count++;
        }
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 != NULL && instance2 != NULL) {
        printf("Data in instance1: %d\n", instance1->data);
        printf("Data in instance2: %d\n", instance2->data);
        printf("Both instances point to the same address: %p == %p\n", instance1, instance2);
    }

    if (instance1 != NULL) {
        free(instance1);
    }

    return 0;
}