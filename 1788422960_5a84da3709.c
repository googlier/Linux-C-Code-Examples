#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Design Pattern: Factory Method
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(Shape* shape) {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapes[10][10] = {"circle", "square", "circle", "square", "circle", "square", "circle", "square", "circle", "square"};
    int n = sizeof(shapes)/sizeof(shapes[0]);

    for (int i = 0; i < n; i++) {
        Shape* shape = createShape(shapes[i]);
        if (shape) {
            shape->draw(shape);
            free(shape);
        }
    }

    return 0;
}