#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern to ensure only one instance of the logger
static FILE* logger = NULL;

// Singleton instance
static FILE* get_logger() {
    if (logger == NULL) {
        logger = fopen("log.txt", "a");
    }
    return logger;
}

// Factory pattern to create different types of shapes
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void draw_circle() {
    fprintf(get_logger(), "Drawing Circle\n");
}

void draw_square() {
    fprintf(get_logger(), "Drawing Square\n");
}

Shape* create_circle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = draw_circle;
    return circle;
}

Shape* create_square() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = draw_square;
    return square;
}

// Abstract Factory pattern to create families of related objects
typedef struct ShapeFactory {
    Shape* (*create_circle)();
    Shape* (*create_square)();
} ShapeFactory;

ShapeFactory* create_shape_factory(const char* type) {
    if (strcmp(type, "2D") == 0) {
        ShapeFactory* factory = (ShapeFactory*)malloc(sizeof(ShapeFactory));
        factory->create_circle = create_circle;
        factory->create_square = create_square;
        return factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    ShapeFactory* factory = create_shape_factory("2D");
    if (factory == NULL) {
        fprintf(get_logger(), "Invalid factory type\n");
        return 1;
    }

    Shape* shapes[SIZE];
    for (int i = 0; i < SIZE; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = factory->create_circle();
        } else {
            shapes[i] = factory->create_square();
        }
    }

    for (int i = 0; i < SIZE; i++) {
        shapes[i]->draw(shapes[i]);
        free(shapes[i]);
    }

    free(factory);
    fclose(get_logger());
    return 0;
}