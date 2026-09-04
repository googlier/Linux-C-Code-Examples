#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct Singleton {
    int *data;
    int size;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 1000;
        }
        instance.size = ARRAY_SIZE;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Factory {
    struct Singleton *(*createSingleton)();
} Factory;

Factory factory = {
    .createSingleton = getInstance
};

int main() {
    srand(time(NULL));
    Singleton *singleton = factory.createSingleton();
    printf("Size of data: %d\n", singleton->size);
    printf("Data at index 500: %d\n", singleton->data[500]);
    free(singleton->data);
    return 0;
}