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

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory(int type) {
    Factory* factory = malloc(sizeof(Factory));
    switch (type) {
        case 1:
            factory->create = getInstance;
            break;
        default:
            printf("Unknown type\n");
            factory->create = NULL;
            break;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    Factory* factory = createFactory(type);
    Singleton* singleton = factory->create();
    singleton->value = rand() % 100;
    printf("Singleton value: %d\n", singleton->value);
    free(factory);
    return 0;
}