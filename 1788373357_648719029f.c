#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*operation)();
} Factory;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

Factory* createFactory(int choice) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (choice == 1) {
        factory->operation = operationA;
    } else {
        factory->operation = operationB;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singletonInstance = getInstance();
    singletonInstance->value = 42;

    // Factory Pattern
    Factory* factory = createFactory(rand() % 2 + 1);
    factory->operation();

    return 0;
}