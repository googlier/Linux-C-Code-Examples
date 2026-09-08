#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;

    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton Instance Data: %d\n", singletonInstance->data);

    return 0;
}