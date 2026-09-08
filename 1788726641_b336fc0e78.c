#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Factory Method
typedef struct {
    void (*create)(int);
} Shape;

void circle(int radius) {
    printf("Circle with radius: %d\n", radius);
}

void rectangle(int width, int height) {
    printf("Rectangle with width: %d and height: %d\n", width, height);
}

Shape* create_shape(char type) {
    if (type == 'c') {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->create = circle;
    } else if (type == 'r') {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->create = rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Shape* shapes[ARRAY_SIZE];
    int shape_types[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        shape_types[i] = rand() % 2 == 0 ? 'c' : 'r';
        shapes[i] = create_shape(shape_types[i]);
        if (shape_types[i] == 'c') {
            shapes[i]->create(rand() % 50);
        } else if (shape_types[i] == 'r') {
            shapes[i]->create(rand() % 20, rand() % 20);
        }
        free(shapes[i]);
    }

    return 0;
}