#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 42;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->data = randomNumber;

    printf("Singleton data: %d\n", singleton->data);

    return 0;
}