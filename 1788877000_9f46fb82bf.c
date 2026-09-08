#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createProductA() {
    printf("Creating Product A\n");
}

void createProductB() {
    printf("Creating Product B\n");
}

Factory* getFactory(char* type) {
    Factory* factory = malloc(sizeof(Factory));
    if (strcmp(type, "A") == 0) {
        factory->create = createProductA;
    } else if (strcmp(type, "B") == 0) {
        factory->create = createProductB;
    } else {
        factory->create = NULL;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    char type = (rand() % 2 == 0) ? 'A' : 'B';
    Factory* factory = getFactory(&type);
    if (factory->create != NULL) {
        factory->create();
    } else {
        printf("Invalid type\n");
    }

    free(factory);

    return 0;
}