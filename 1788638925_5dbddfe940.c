#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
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

// Factory Method Pattern Implementation
typedef struct {
    void (*create)();
} Creator;

void createProductA() {
    Singleton* singleton = getInstance();
    printf("Product A: Singleton value = %d\n", singleton->value);
}

void createProductB() {
    Singleton* singleton = getInstance();
    printf("Product B: Singleton value = %d\n", singleton->value);
}

Creator* createFactory() {
    Creator* factory = (Creator*)malloc(sizeof(Creator));
    int choice = rand() % 2;
    if (choice == 0) {
        factory->create = createProductA;
    } else {
        factory->create = createProductB;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Creator* factory = createFactory();
    factory->create();

    return 0;
}