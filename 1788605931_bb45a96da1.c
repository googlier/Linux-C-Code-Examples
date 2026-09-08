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
        if (instance != NULL) {
            instance->data = rand() % 100;
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 == instance2) {
        printf("Both instances point to the same memory address\n");
        printf("Data: %d\n", instance1->data);
    } else {
        printf("Both instances point to different memory addresses\n");
    }

    free(instance1);
    return 0;
}