#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int instance_count;
    int* values;
} Singleton;

Singleton* get_instance() {
    static Singleton instance = {0, NULL};
    if (instance.instance_count < MAX_INSTANCES) {
        instance.values = (int*)malloc(10 * sizeof(int));
        for (int i = 0; i < 10; i++) {
            instance.values[i] = rand() % 100;
        }
        instance.instance_count++;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Rectangle {
    Shape shape;
    int width;
    int height;
} Rectangle;

void draw_circle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->radius = rand() % 10;
    printf("Drawing Circle with radius %d\n", circle->radius);
}

void draw_rectangle() {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->width = rand() % 10;
    rectangle->height = rand() % 10;
    printf("Drawing Rectangle with width %d and height %d\n", rectangle->width, rectangle->height);
}

Shape* create_shape(char type) {
    if (type == 'c') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = draw_circle;
        return circle;
    } else if (type == 'r') {
        Shape* rectangle = (Shape*)malloc(sizeof(Shape));
        rectangle->draw = draw_rectangle;
        return rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = get_instance();
    printf("Singleton Instance Values: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", singleton->values[i]);
    }
    printf("\n");

    // Factory Pattern Usage
    Shape* shapes[5];
    for (int i = 0; i < 5; i++) {
        shapes[i] = create_shape(rand() % 2 == 0 ? 'c' : 'r');
    }

    printf("Drawing Shapes:\n");
    for (int i = 0; i < 5; i++) {
        shapes[i]->draw();
    }

    for (int i = 0; i < 5; i++) {
        free(shapes[i]);
    }

    return 0;
}