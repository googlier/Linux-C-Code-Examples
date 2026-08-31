#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int length;
    int width;
} Rectangle;

typedef struct {
    int base;
    int height;
} Triangle;

typedef union {
    Rectangle rect;
    Triangle tri;
} Shape;

typedef enum {
    SHAPE_RECTANGLE,
    SHAPE_TRIANGLE
} ShapeType;

typedef struct {
    Shape shape;
    ShapeType type;
} ShapeContainer;

ShapeContainer* create_shape(ShapeType type, int length, int width, int base, int height) {
    ShapeContainer* container = (ShapeContainer*)malloc(sizeof(ShapeContainer));
    if (type == SHAPE_RECTANGLE) {
        container->type = SHAPE_RECTANGLE;
        container->shape.rect.length = length;
        container->shape.rect.width = width;
    } else if (type == SHAPE_TRIANGLE) {
        container->type = SHAPE_TRIANGLE;
        container->shape.tri.base = base;
        container->shape.tri.height = height;
    }
    return container;
}

void print_shape(ShapeContainer* container) {
    if (container->type == SHAPE_RECTANGLE) {
        printf("Rectangle: Length = %d, Width = %d\n", container->shape.rect.length, container->shape.rect.width);
    } else if (container->type == SHAPE_TRIANGLE) {
        printf("Triangle: Base = %d, Height = %d\n", container->shape.tri.base, container->shape.tri.height);
    }
}

void free_shape(ShapeContainer* container) {
    free(container);
}

int main() {
    ShapeContainer* shapes[10];
    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = create_shape(SHAPE_RECTANGLE, rand() % 100, rand() % 100, 0, 0);
        } else {
            shapes[i] = create_shape(SHAPE_TRIANGLE, 0, 0, rand() % 100, rand() % 100);
        }
    }

    for (int i = 0; i < 10; i++) {
        print_shape(shapes[i]);
        free_shape(shapes[i]);
    }

    return 0;
}