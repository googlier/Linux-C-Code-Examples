#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int index;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.index = 0;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->index < ARRAY_SIZE) {
        instance->data[instance->index++] = value;
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->index) {
        return instance->data[index];
    }
    return -1;
}

// Problem: Implement a program to generate a random array of integers and
//          find the second largest number in the array using the Singleton
//          Design Pattern.

int main() {
    srand(time(NULL));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addData(rand() % 100);
    }

    int first = -1, second = -1;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int value = getData(i);
        if (value > first) {
            second = first;
            first = value;
        } else if (value > second && value != first) {
            second = value;
        }
    }

    printf("Second largest number: %d\n", second);

    return 0;
}