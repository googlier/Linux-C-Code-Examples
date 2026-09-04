#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*operation)();
} FactoryMethod;

FactoryMethod* createFactoryMethod(int type) {
    FactoryMethod* method;
    method = (FactoryMethod*)malloc(sizeof(FactoryMethod));
    if (type == 1) {
        method->operation = []() { printf("Operation 1\n"); };
    } else {
        method->operation = []() { printf("Operation 2\n"); };
    }
    return method;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Method Pattern Usage
    int type = rand() % 2 + 1;
    FactoryMethod* method = createFactoryMethod(type);
    method->operation();

    free(method);

    return 0;
}