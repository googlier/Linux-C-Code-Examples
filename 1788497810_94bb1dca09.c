#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* ShapeFactory(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "Square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* shapes[] = {"Circle", "Square"};
    Shape* myShapes[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        myShapes[i] = ShapeFactory(shapes[rand() % 2]);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        myShapes[i]->draw();
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        free(myShapes[i]);
    }

    return 0;
}