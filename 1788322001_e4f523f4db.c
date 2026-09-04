#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*create)();
} Shape;

void createCircle() {
    printf("Creating Circle\n");
}

void createSquare() {
    printf("Creating Square\n");
}

Shape* shapeFactory(char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->create = createCircle;
        return circle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->create = createSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapes[10][10] = {"CIRCLE", "SQUARE", "CIRCLE", "SQUARE", "CIRCLE", "SQUARE", "CIRCLE", "SQUARE", "CIRCLE", "SQUARE"};
    int numShapes = 10;

    for (int i = 0; i < numShapes; i++) {
        Shape* shape = shapeFactory(shapes[i]);
        if (shape != NULL) {
            shape->create();
        }
    }

    return 0;
}