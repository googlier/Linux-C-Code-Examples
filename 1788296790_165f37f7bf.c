#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*generate)(void);
} Shape;

void circleGenerate(void) {
    printf("Circle\n");
}

void squareGenerate(void) {
    printf("Square\n");
}

Shape* shapeFactory(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        static Shape shape = {circleGenerate};
        return &shape;
    } else if (strcmp(shapeType, "square") == 0) {
        static Shape shape = {squareGenerate};
        return &shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* shapes[] = {"circle", "square"};
    int randomIndex = rand() % 2;
    Shape* shape = shapeFactory(shapes[randomIndex]);
    if (shape != NULL) {
        shape->generate();
    }
    return 0;
}