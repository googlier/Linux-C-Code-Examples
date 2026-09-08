#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Factory Method
// Abstract class
typedef struct {
    void (*draw)();
} Shape;

// Concrete class
typedef struct {
    Shape shape;
} Circle;

typedef struct {
    Shape shape;
} Square;

// Factory method
Shape* create_shape(char* type) {
    if (strcmp(type, "circle") == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = (void (*)())(void (*)())printf("Drawing a Circle\n");
        return (Shape*)circle;
    } else if (strcmp(type, "square") == 0) {
        Square* square = (Square*)malloc(sizeof(Square));
        square->shape.draw = (void (*)())(void (*)())printf("Drawing a Square\n");
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* shapes[2] = {"circle", "square"};
    int shape_type = rand() % 2;
    Shape* shape = create_shape(shapes[shape_type]);
    if (shape) {
        shape->draw();
        free(shape);
    }
    return 0;
}