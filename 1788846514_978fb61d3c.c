#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern
typedef struct {
    void (*display)(void);
} Shape;

typedef struct {
    Shape shape;
} Circle;

typedef struct {
    Shape shape;
} Square;

Circle* createCircle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.display = (void (*)(void))printf("Circle\n");
    return circle;
}

Square* createSquare() {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.display = (void (*)(void))printf("Square\n");
    return square;
}

typedef Shape* (*ShapeFactory)(void);

ShapeFactory getShapeFactory(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        return createCircle;
    } else if (strcmp(shapeType, "square") == 0) {
        return createSquare;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapes[2][6] = {"circle", "square"};
    ShapeFactory shapeFactory = getShapeFactory(shapes[rand() % 2]);

    if (shapeFactory != NULL) {
        Shape* shape = shapeFactory();
        shape->display();
        free(shape);
    } else {
        printf("Unknown shape type\n");
    }

    return 0;
}