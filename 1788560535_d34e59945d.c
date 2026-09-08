#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct {
    void (*create)(void);
} Shape;

void createCircle(void) {
    printf("Circle created\n");
}

void createSquare(void) {
    printf("Square created\n");
}

Shape* shapeFactory(char type) {
    if (type == 'C') {
        static Shape circle = {createCircle};
        return &circle;
    } else if (type == 'S') {
        static Shape square = {createSquare};
        return &square;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = shapeFactory(shapeType);
    if (shape) {
        shape->create();
    }
    return 0;
}