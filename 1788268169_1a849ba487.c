#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* ShapeFactory(char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* shapes[] = {"CIRCLE", "SQUARE"};
    int numShapes = sizeof(shapes) / sizeof(shapes[0]);

    for (int i = 0; i < 5; i++) {
        char* shapeType = shapes[rand() % numShapes];
        Shape* shape = ShapeFactory(shapeType);
        if (shape != NULL) {
            shape->draw(shape);
            free(shape);
        }
    }

    return 0;
}