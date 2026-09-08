#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

int getData(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(0));

    int numbers[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        numbers[i] = rand() % 100;
    }

    Singleton* singletonInstance = getInstance();
    setData(singletonInstance, numbers[0]);

    int min = numbers[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (numbers[i] < min) {
            min = numbers[i];
            setData(singletonInstance, min);
        }
    }

    printf("Minimum value in the array: %d\n", getData(singletonInstance));

    return 0;
}