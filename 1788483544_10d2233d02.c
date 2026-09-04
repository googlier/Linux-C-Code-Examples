#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Singleton
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

int main() {
    srand(time(0));

    int array[SIZE];
    for(int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    int sum = 0;
    for(int i = 0; i < SIZE; i++) {
        sum += array[i];
    }

    Singleton* singleton = getInstance();
    singleton->data = sum;

    printf("Sum of array: %d\n", singleton->data);

    return 0;
}