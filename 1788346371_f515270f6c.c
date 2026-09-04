#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int* array;
    int size;
    int currentIndex;
} SingletonArray;

SingletonArray* SingletonArray_getInstance() {
    static SingletonArray instance = {0};
    if (instance.array == 0) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        instance.currentIndex = 0;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 1000;
        }
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int value);
} Observer;

void Observer_register(Observer* observer, void (*updateFunction)(int value)) {
    observer->update = updateFunction;
}

void notifyObservers(int value) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        SingletonArray* instance = SingletonArray_getInstance();
        if (instance->array[i] % 2 == 0) {
            Observer* observer = (Observer*)&instance->array[i];
            observer->update(value);
        }
    }
}

void printValue(int value) {
    printf("Received value: %d\n", value);
}

int main() {
    SingletonArray* instance = SingletonArray_getInstance();
    Observer observer;
    Observer_register(&observer, printValue);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        notifyObservers(instance->array[i]);
    }

    return 0;
}