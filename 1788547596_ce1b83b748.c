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
    void (*create)();
} Factory;

Factory* getFactory(char* type) {
    if (strcmp(type, "A") == 0) {
        return (Factory*)malloc(sizeof(Factory));
    } else if (strcmp(type, "B") == 0) {
        return (Factory*)malloc(sizeof(Factory));
    } else {
        return NULL;
    }
}

void FactoryA() {
    printf("Factory A created\n");
}

void FactoryB() {
    printf("Factory B created\n");
}

int main() {
    srand(time(NULL));

    // Singleton usage
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    // Factory usage
    char type;
    printf("Enter Factory type (A/B): ");
    scanf("%c", &type);
    Factory* factory = getFactory(&type);
    if (factory != NULL) {
        if (type == 'A') {
            factory->create = FactoryA;
        } else if (type == 'B') {
            factory->create = FactoryB;
        }
        factory->create();
    } else {
        printf("Invalid Factory type\n");
    }

    free(factory);

    return 0;
}