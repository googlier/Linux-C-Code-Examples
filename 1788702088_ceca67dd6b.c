#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} Creator;

void ConcreteProductA() {
    printf("Creating Product A\n");
}

void ConcreteProductB() {
    printf("Creating Product B\n");
}

Creator creators[2] = { { ConcreteProductA }, { ConcreteProductB } };

void* FactoryCreate(int productType) {
    return creators[productType].create;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = SingletonGetInstance();
    printf("Singleton value: %d\n", singleton->value);

    int productType = rand() % 2;
    void (*creator)() = FactoryCreate(productType);
    creator();

    return 0;
}