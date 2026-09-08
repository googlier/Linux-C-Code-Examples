#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));

    factory.create();

    return 0;
}