#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Pattern
typedef struct {
    void (*create)(int*);
} Shape;

void drawCircle(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void drawRectangle(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 200;
    }
}

void drawSquare(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 150;
    }
}

Shape shapes[] = {
    {drawCircle},
    {drawRectangle},
    {drawSquare}
};

int main() {
    srand(time(NULL));
    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    
    int choice = rand() % 3;
    shapes[choice].create(array);
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    
    free(array);
    return 0;
}