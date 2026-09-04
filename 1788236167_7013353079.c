#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} ShapeFactory;

int createCircle(int radius) {
    return radius * radius * 3.14;
}

int createSquare(int side) {
    return side * side;
}

ShapeFactory shapeFactory = {
    .create = NULL
};

void setShapeFactory(char* type) {
    if (strcmp(type, "circle") == 0) {
        shapeFactory.create = createCircle;
    } else if (strcmp(type, "square") == 0) {
        shapeFactory.create = createSquare;
    }
}

int main() {
    srand(time(NULL));
    char* shapes[] = {"circle", "square"};
    int numShapes = sizeof(shapes) / sizeof(shapes[0]);
    int randomIndex = rand() % numShapes;
    char* randomShape = shapes[randomIndex];

    setShapeFactory(randomShape);

    int size = rand() % 10 + 1;
    if (shapeFactory.create) {
        printf("Area of %s with size %d is %d\n", randomShape, size, shapeFactory.create(size));
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}