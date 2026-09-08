#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Factory pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* createShape(char* shapeType) {
    Shape* shape;
    if (strcmp(shapeType, "circle") == 0) {
        shape = malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (strcmp(shapeType, "square") == 0) {
        shape = malloc(sizeof(Shape));
        shape->draw = drawSquare;
    } else {
        return NULL;
    }
    return shape;
}

void destroyShape(Shape* shape) {
    free(shape);
}

int main() {
    srand(time(NULL));
    char* shapes[] = {"circle", "square"};
    Shape* shapesArray[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        shapesArray[i] = createShape(shapes[rand() % 2]);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        shapesArray[i]->draw();
        destroyShape(shapesArray[i]);
    }

    return 0;
}