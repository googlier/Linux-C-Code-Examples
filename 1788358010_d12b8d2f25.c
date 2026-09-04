#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*create)(void);
} Shape;

void createCircle(void) {
    printf("Circle Created\n");
}

void createSquare(void) {
    printf("Square Created\n");
}

Shape* shapeFactory(char* shapeType) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (strcmp(shapeType, "CIRCLE") == 0) {
        shape->create = createCircle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        shape->create = createSquare;
    } else {
        printf("Unknown Shape\n");
        free(shape);
        return NULL;
    }
    return shape;
}

int main() {
    srand(time(NULL));
    int randomNum = rand() % 2;
    Shape* shape = shapeFactory(randomNum ? "CIRCLE" : "SQUARE");
    if (shape != NULL) {
        shape->create();
        free(shape);
    }
    return 0;
}