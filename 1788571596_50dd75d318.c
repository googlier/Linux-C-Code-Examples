#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int* firstTime) {
    static Singleton* instance = NULL;
    if (instance == NULL && (*firstTime)) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        (*firstTime) = 0;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int firstTime = 1;

    Singleton* singletonInstance = getInstance(&firstTime);
    printf("Singleton data: %d\n", singletonInstance->data);

    // Ensuring only one instance is created
    Singleton* anotherInstance = getInstance(&firstTime);
    if (anotherInstance == singletonInstance) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    free(singletonInstance);
    return 0;
}