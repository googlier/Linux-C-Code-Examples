#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.value == 0) {
        instance.value = rand() % 100;
        instance.get_value = &getInstance->value;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

Factory* getFactory(char* type) {
    if (strcmp(type, "A") == 0) {
        static Factory factoryA = {&createProductA};
        return &factoryA;
    } else if (strcmp(type, "B") == 0) {
        static Factory factoryB = {&createProductB};
        return &factoryB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->get_value());

    Factory* factory = getFactory("A");
    if (factory != NULL) {
        factory->create();
    }

    factory = getFactory("B");
    if (factory != NULL) {
        factory->create();
    }

    return 0;
}