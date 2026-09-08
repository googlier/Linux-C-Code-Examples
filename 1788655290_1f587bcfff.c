#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getSingletonInstance();
    Singleton* instance2 = getSingletonInstance();

    printf("Data from instance1: %d\n", instance1->data);
    printf("Data from instance2: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Singleton pattern is working correctly.\n");
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }

    free(instance1);
    return 0;
}