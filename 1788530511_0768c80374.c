#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct {
    void (*generate)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(int type) {
    if (type == 0) {
        static Shape circle = {drawCircle};
        return &circle;
    } else {
        static Shape square = {drawSquare};
        return &square;
    }
}

int main() {
    srand(time(NULL));
    int shapeType = rand() % 2;

    Shape* shape = createShape(shapeType);
    shape->generate();

    return 0;
}