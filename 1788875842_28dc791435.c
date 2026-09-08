#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static struct Singleton* instance = NULL

struct Singleton {
    int value;
    SINGLETON_INSTANCE;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void displaySingletonValue() {
    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    displaySingletonValue();
    return 0;
}