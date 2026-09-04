#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        Singleton* instance = factory.createInstance();
        instance->data = 42;
        printf("Singleton data: %d\n", instance->data);
    } else {
        Singleton* instance = factory.createInstance();
        instance->data = 123;
        printf("Singleton data: %d\n", instance->data);
    }

    return 0;
}