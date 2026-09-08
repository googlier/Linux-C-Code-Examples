#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*getRandomValue)(struct Singleton*);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->getRandomValue = &Singleton::getRandomValue;
    }
    return instance;
}

int Singleton::getRandomValue(Singleton* self) {
    return self->value;
}

// Problem: Generate a random number between 0 and 100 and store it in a singleton object
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->getRandomValue(singleton));
    return 0;
}