#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int numShapes = rand() % 10 + 1;

    Shape** shapes = (Shape**)malloc(numShapes * sizeof(Shape*));

    for (int i = 0; i < numShapes; i++) {
        char* shapeType = rand() % 2 == 0 ? "circle" : "square";
        shapes[i] = createShape(shapeType);
        if (shapes[i] != NULL) {
            shapes[i]->draw();
        }
    }

    for (int i = 0; i < numShapes; i++) {
        if (shapes[i] != NULL) {
            free(shapes[i]);
        }
    }
    free(shapes);

    return 0;
}