#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char shapeType) {
    Shape* shape;
    if (shapeType == 'C') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (shapeType == 'S') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

// Singleton Pattern
static Shape* singletonShape = NULL;

Shape* getSingletonShape(char shapeType) {
    if (singletonShape == NULL) {
        singletonShape = createShape(shapeType);
    }
    return singletonShape;
}

int main() {
    srand(time(NULL));

    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();

    shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* singleton = getSingletonShape(shapeType);
    singleton->draw();

    free(shape);
    free(singletonShape);

    return 0;
}