#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern implementation
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        initialized = 1;
    }

    return &instance;
}

// Factory pattern implementation
typedef struct {
    int (*generateRandomNumber)();
} Factory;

Factory* createFactory() {
    Factory *factory = (Factory *)malloc(sizeof(Factory));
    factory->generateRandomNumber = getInstance->data[rand() % getInstance->size];
    return factory;
}

int main() {
    Factory *factory = createFactory();
    int randomNumber = factory->generateRandomNumber();

    printf("Random Number: %d\n", randomNumber);

    free(factory->data);
    free(factory);

    return 0;
}