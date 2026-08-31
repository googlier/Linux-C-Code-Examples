```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_INSTANCE(type) \
    ((type*)singleton_get_instance(sizeof(type)))

typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

void* singleton_get_instance(size_t size) {
    static Singleton instance;
    if (!instance.instance) {
        instance.instance = malloc(size);
        if (!instance.instance) return NULL;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw_circle)(void);
} Circle;

typedef struct Square {
    Shape shape;
    void (*draw_square)(void);
} Square;

Shape* create_circle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = (void (*)(void))circle->draw_circle;
    circle->draw_circle = (void (*)(void))draw_circle;
    return (Shape*)circle;
}

Shape* create_square() {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = (void (*)(void))square->draw_square;
    square->draw_square = (void (*)(void))draw_square;
    return (Shape*)square;
}

void draw_circle() {
    printf("Drawing a Circle\n");
}

void draw_square() {
    printf("Drawing a Square\n");
}

int main() {
    srand(time(NULL));
    Shape* shape = NULL;
    int choice = rand() % 2;

    if (choice == 0) {
        shape = create_circle();
    } else {
        shape = create_square();
    }

    shape->draw();

    free(shape);

    return 0;
}
```