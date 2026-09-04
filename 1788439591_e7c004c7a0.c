#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    Singleton* instance = getInstance();
    free(instance);
}

int main() {
    srand(time(0));
    Singleton* instance1 = getInstance();
    printf("Instance 1 data: %d\n", instance1->data);
    Singleton* instance2 = getInstance();
    printf("Instance 2 data: %d\n", instance2->data);
    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }
    destroyInstance();
    return 0;
}