#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method design pattern
typedef struct {
    void (*draw)(void);
} Shape;

Shape* create_shape(char type) {
    if (type == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = (void (*)(void))printf("Drawing a Circle\n");
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = (void (*)(void))printf("Drawing a Square\n");
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shape_type = 'A' + rand() % 2; // Randomly choose 'C' or 'S'
    Shape* shape = create_shape(shape_type);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }
    return 0;
}