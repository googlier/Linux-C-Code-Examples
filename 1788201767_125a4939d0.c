#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(int shapeType) {
    Shape* shape;
    switch(shapeType) {
        case 1:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->draw = drawCircle;
            break;
        case 2:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->draw = drawSquare;
            break;
        default:
            printf("Unknown shape type\n");
            return NULL;
    }
    return shape;
}

int main(void) {
    srand(time(NULL));
    int shapeType = rand() % 2 + 1; // Randomly choose between 1 and 2
    Shape* myShape = createShape(shapeType);
    if(myShape != NULL) {
        myShape->draw();
        free(myShape);
    }
    return 0;
}