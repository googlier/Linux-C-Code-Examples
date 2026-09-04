#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Pattern
typedef struct {
    void (*generate)(int[], int);
} Shape;

void circle(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void square(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100 * rand() % 100;
    }
}

Shape* createShape(int type) {
    static Shape shapes[2];
    if (shapes[0].generate == NULL) {
        shapes[0].generate = circle;
        shapes[1].generate = square;
    }
    return &shapes[type];
}

int main() {
    srand(time(0));
    int type = rand() % 2;
    int arr[SIZE];
    Shape* shape = createShape(type);
    shape->generate(arr, SIZE);
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}