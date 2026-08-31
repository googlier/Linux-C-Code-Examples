#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    switch (type) {
        case 0:
            factory->create = NULL; // Null Factory
            break;
        case 1:
            factory->create = getInstance; // Singleton Factory
            break;
        default:
            factory->create = NULL; // Invalid Factory
            break;
    }
    return factory;
}

// Main function
int main() {
    srand(time(NULL));

    Factory* factory = createFactory(1); // Create Singleton Factory
    if (factory->create != NULL) {
        Singleton* singleton = factory->create();
        printf("Singleton value: %d\n", getValue(singleton));
        setValue(singleton, 200);
        printf("Updated Singleton value: %d\n", getValue(singleton));
    } else {
        printf("Invalid Factory\n");
    }

    free(factory);
    return 0;
}