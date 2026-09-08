#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    int (*generate)();
} Factory;

int generateEven() {
    return rand() % 2 * 2;
}

int generateOdd() {
    return (rand() % 2 * 2) + 1;
}

Factory factories[] = {
    {generateEven},
    {generateOdd}
};

int (*getFactory(int type))() {
    if (type == 0 || type == 1) {
        return factories[type].generate;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Factory* factory = getFactory(rand() % 2);
    if (factory != NULL) {
        int number = factory->generate();
        printf("Generated Number: %d\n", number);
    } else {
        printf("Invalid Factory Type\n");
    }

    return 0;
}