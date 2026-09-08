#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(char* type) {
    Shape* shape;
    if (strcmp(type, "circle") == 0) {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (strcmp(type, "square") == 0) {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
    } else {
        shape = NULL;
    }
    return shape;
}

void destroyShape(Shape* shape) {
    free(shape);
}

int main() {
    srand(time(NULL));
    char* shapes[] = {"circle", "square"};
    Shape* shape = createShape(shapes[rand() % 2]);
    if (shape != NULL) {
        shape->draw();
        destroyShape(shape);
    } else {
        printf("Invalid shape type\n");
    }
    return 0;
}