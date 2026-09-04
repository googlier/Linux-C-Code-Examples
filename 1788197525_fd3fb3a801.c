#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*operation)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* shapeFactory(char type) {
    if (type == 'C') {
        return (Shape*) malloc(sizeof(Shape));
        ((Shape*)malloc)->operation = drawCircle;
    } else if (type == 'S') {
        return (Shape*) malloc(sizeof(Shape));
        ((Shape*)malloc)->operation = drawSquare;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = shapeFactory(shapeType);
    if (shape != NULL) {
        shape->operation();
        free(shape);
    }
    return 0;
}