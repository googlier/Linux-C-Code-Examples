#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*create)();
} Shape;

void createCircle() {
    printf("Creating a Circle\n");
}

void createSquare() {
    printf("Creating a Square\n");
}

Shape* shapeFactory(char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        return (Shape*) malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->create = createCircle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        return (Shape*) malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->create = createSquare;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char* shapes[] = {"CIRCLE", "SQUARE"};
    Shape* shape = shapeFactory(shapes[rand() % 2]);
    if (shape != NULL) {
        shape->create();
        free(shape);
    }
    return 0;
}