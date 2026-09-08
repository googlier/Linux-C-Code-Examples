#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Creator;

void createConcreteProductA() {
    printf("Product A created\n");
}

void createConcreteProductB() {
    printf("Product B created\n");
}

Creator creators[] = { {createConcreteProductA}, {createConcreteProductB} };

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    int choice = rand() % 2;
    (creators[choice].create)();

    return 0;
}