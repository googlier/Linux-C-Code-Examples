#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(int shapeType) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (shapeType == 1) {
        shape->draw = drawCircle;
    } else if (shapeType == 2) {
        shape->draw = drawSquare;
    } else {
        printf("Unknown shape type\n");
        exit(1);
    }
    return shape;
}

int main() {
    srand(time(NULL));
    int shapeType = rand() % 2 + 1;
    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);
    return 0;
}