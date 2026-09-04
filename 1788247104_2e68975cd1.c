#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int *numbers;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = 0;
        instance->numbers = (int*) malloc(10 * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < 10; i++) {
            instance->numbers[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* getFactory() {
    static Factory *factory = NULL;
    if (factory == NULL) {
        factory = (Factory*) malloc(sizeof(Factory));
        factory->createInstance = getInstance;
    }
    return factory;
}

int main() {
    Factory *factory = getFactory();
    Singleton *singleton = factory->createInstance();
    printf("Data: %d\n", singleton->data);
    printf("Numbers: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", singleton->numbers[i]);
    }
    printf("\n");
    free(singleton->numbers);
    free(singleton);
    free(factory);
    return 0;
}