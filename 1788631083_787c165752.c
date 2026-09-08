#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawCircle;
    } else if (shapeType == 'S') {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawSquare;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);
    return 0;
}