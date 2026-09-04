#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void displaySingletonValue() {
    struct Singleton* singleton = getSingletonInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    displaySingletonValue();
    return 0;
}