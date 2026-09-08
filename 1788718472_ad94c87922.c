#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;
    if (instance == NULL && count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        count++;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} FactoryMethod;

typedef struct {
    FactoryMethod method;
} Creator;

void createConcreteProduct1() {
    Singleton* singleton = getInstance();
    printf("Product 1: %d\n", singleton->value);
}

void createConcreteProduct2() {
    Singleton* singleton = getInstance();
    printf("Product 2: %d\n", singleton->value);
}

Creator creator1 = {{createConcreteProduct1}};
Creator creator2 = {{createConcreteProduct2}};

int main() {
    srand(time(NULL));
    Creator* creators[] = {&creator1, &creator2};
    int n = sizeof(creators) / sizeof(creators[0]);
    for (int i = 0; i < n; i++) {
        (creators[i]->method.create)();
    }
    return 0;
}