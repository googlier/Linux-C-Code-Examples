#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createEvenNumbers(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = (i + 1) * 2;
    }
}

void createOddNumbers(int* arr) {
    for (int i = 0; i < SIZE; i++) {
        arr[i] = (i + 1) * 2 - 1;
    }
}

Factory evenFactory = {createEvenNumbers};
Factory oddFactory = {createOddNumbers};

int main() {
    srand(time(NULL));

    Factory* factory = (rand() % 2) ? &evenFactory : &oddFactory;

    int arr[SIZE];
    factory->create(arr);

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}