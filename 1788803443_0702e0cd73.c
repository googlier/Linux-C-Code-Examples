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
    void (*create)(int);
    int data;
} Factory;

void createObject(Factory* factory, int value) {
    factory->data = value;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Method Usage
    Factory factory;
    factory.create = createObject;
    factory.create(&factory, 42);
    printf("Factory Data: %d\n", factory.data);

    // Strategy Usage
    Strategy strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy.operation = add;
    } else {
        strategy.operation = subtract;
    }
    strategy.operation(10, 5);

    return 0;
}