#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*generate)();
} Shape;

void generateCircle() {
    printf("Generating Circle\n");
}

void generateSquare() {
    printf("Generating Square\n");
}

Shape* shapeFactory(char* shapeType) {
    Shape* shape;
    if (strcmp(shapeType, "circle") == 0) {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->generate = generateCircle;
    } else if (strcmp(shapeType, "square") == 0) {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->generate = generateSquare;
    } else {
        shape = NULL;
    }
    return shape;
}

int main() {
    srand(time(NULL));
    int randomNum = rand() % 2;
    char* shapeType;
    if (randomNum == 0) {
        shapeType = "circle";
    } else {
        shapeType = "square";
    }

    Shape* shape = shapeFactory(shapeType);
    if (shape != NULL) {
        shape->generate();
    } else {
        printf("Invalid shape type\n");
    }

    free(shape);
    return 0;
}