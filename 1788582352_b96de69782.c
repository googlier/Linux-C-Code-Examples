#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < ARRAY_SIZE) {
        instance->data[instance->count++] = value;
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1;
}

// Problem: Generate an array of random numbers and print the sum of even numbers

int main() {
    srand(time(NULL));
    addData(5);
    addData(10);
    addData(15);
    addData(20);
    addData(25);

    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int num = getData(i);
        if (num != -1 && num % 2 == 0) {
            sum += num;
        }
    }

    printf("Sum of even numbers: %d\n", sum);

    return 0;
}