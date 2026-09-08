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
    void (*create)(Singleton*);
} Factory;

void createSingleton(Singleton* instance) {
    instance->data = rand() % 100;
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Singleton* anotherSingleton = getInstance();
    printf("Another singleton data: %d\n", anotherSingleton->data);

    factory.create(singleton);
    printf("Factory created singleton data: %d\n", singleton->data);

    return 0;
}