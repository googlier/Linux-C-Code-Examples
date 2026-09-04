#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Pattern
typedef struct {
    void (*create)(int*);
} Shape;

void createCircle(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100; // Random values for circle
    }
}

void createSquare(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i * i; // Square values for square
    }
}

Shape circle = {createCircle};
Shape square = {createSquare};

int main() {
    srand(time(NULL));
    Shape* shapes[] = {&circle, &square};
    int choice = rand() % 2; // Randomly choose circle or square
    int arr[ARRAY_SIZE];

    shapes[choice]->create(arr);

    printf("Shape selected: %s\n", choice == 0 ? "Circle" : "Square");
    printf("Elements: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}