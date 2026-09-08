#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Factory Design Pattern
typedef struct {
    void (*generate)(int*);
} Shape;

void circle(int* array) {
    int radius = rand() % 10 + 1;
    for (int i = 0; i < SIZE; i++) {
        array[i] = radius * radius * 3.14;
    }
}

void square(int* array) {
    int side = rand() % 10 + 1;
    for (int i = 0; i < SIZE; i++) {
        array[i] = side * side;
    }
}

Shape shapes[] = { {circle}, {square} };

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    int array[SIZE];
    shapes[choice].generate(array);
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    return 0;
}