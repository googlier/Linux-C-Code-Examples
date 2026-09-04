#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int current_index;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
        instance.current_index = 0;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*generate)(void);
} FactoryMethod;

int generateRandomNumber() {
    return rand() % 100;
}

FactoryMethod* getFactoryMethod() {
    static FactoryMethod factory;
    factory.generate = generateRandomNumber;
    return &factory;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getSingleton();
    FactoryMethod* factory = getFactoryMethod();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Singleton Data: %d\n", singleton->data[singleton->current_index]);
        singleton->current_index = (singleton->current_index + 1) % singleton->size;
        printf("Factory Generated Number: %d\n", factory->generate());
    }

    free(singleton->data);
    return 0;
}