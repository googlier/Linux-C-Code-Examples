#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Creator;

void createConcreteProductA() {
    Singleton* instance = getInstance();
    printf("Product A: Data = %d\n", instance->data);
}

void createConcreteProductB() {
    Singleton* instance = getInstance();
    printf("Product B: Data = %d\n", instance->data);
}

Creator creators[2] = {
    {createConcreteProductA},
    {createConcreteProductB}
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    creators[choice].create();
    return 0;
}