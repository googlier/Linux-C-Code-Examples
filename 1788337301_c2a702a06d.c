#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Pattern
typedef struct {
    void (*create)(int*, int);
} Shape;

void createCircle(int* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void createRectangle(int* array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 200;
    }
}

// Strategy Pattern
typedef struct {
    void (*draw)(int*, int);
} DrawingStrategy;

void drawCircle(int* array, int size) {
    printf("Drawing circles with values: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void drawRectangle(int* array, int size) {
    printf("Drawing rectangles with values: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    Shape* shape = NULL;
    DrawingStrategy* strategy = NULL;

    int choice = rand() % 2;

    if (choice == 0) {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->create = createCircle;
    } else {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->create = createRectangle;
    }

    int array[ARRAY_SIZE];
    shape->create(array, ARRAY_SIZE);

    if (choice == 0) {
        strategy = (DrawingStrategy*)malloc(sizeof(DrawingStrategy));
        strategy->draw = drawCircle;
    } else {
        strategy = (DrawingStrategy*)malloc(sizeof(DrawingStrategy));
        strategy->draw = drawRectangle;
    }

    strategy->draw(array, ARRAY_SIZE);

    free(shape);
    free(strategy);

    return 0;
}