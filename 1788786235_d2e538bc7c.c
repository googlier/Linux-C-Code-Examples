#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int value;
} Singleton;

Singleton* Singleton_instance = NULL;

Singleton* Singleton_getInstance() {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        Singleton_instance->value = rand() % 100;
    }
    return Singleton_instance;
}

// Factory design pattern implementation
typedef struct {
    Singleton* (*create)();
} Factory;

Factory factories[2] = {
    {Singleton_getInstance},
    {Singleton_getInstance}
};

Factory* Factory_getRandomFactory() {
    return &factories[rand() % 2];
}

int main() {
    srand(time(NULL));

    Factory* factory = Factory_getRandomFactory();
    Singleton* instance = factory->create();
    printf("Random value: %d\n", instance->value);

    free(instance);
    return 0;
}