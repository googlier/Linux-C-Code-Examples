#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Factory Pattern
typedef struct Shape {
    char* type;
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(Shape* shape) {
    printf("Drawing Square\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->type = "circle";
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(type, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->type = "square";
        square->draw = drawSquare;
        return square;
    } else {
        return NULL;
    }
}

int main() {
    char types[5][10] = {"circle", "square", "circle", "square", "circle"};
    for (int i = 0; i < 5; i++) {
        Shape* shape = createShape(types[i]);
        if (shape != NULL) {
            shape->draw(shape);
            free(shape);
        }
    }
    return 0;
}