#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* getFactory(int type) {
    static Factory factory;
    factory.create = (type == 1) ? getInstance : NULL;
    return &factory;
}

int main() {
    srand(time(NULL));

    int choice = rand() % 2 + 1;
    Factory* factory = getFactory(choice);
    Singleton* singleton = factory->create();

    if (singleton) {
        singleton->value = rand() % 100;
        printf("Singleton value: %d\n", singleton->value);
    } else {
        printf("Factory creation failed\n");
    }

    return 0;
}