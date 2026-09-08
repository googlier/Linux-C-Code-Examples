#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static struct Singleton* instances[MAX_INSTANCES] = {NULL};
static int instance_count = 0;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instances[instance_count++] = (struct Singleton*)malloc(sizeof(struct Singleton));
        instances[instance_count-1]->data = rand() % 100;
    }
    return instances[0];
}

// Factory Design Pattern
struct Shape {
    void (*draw)(struct Shape*);
};

struct Circle {
    struct Shape shape;
    int radius;
};

struct Square {
    struct Shape shape;
    int side;
};

void drawCircle(struct Shape* shape) {
    struct Circle* circle = (struct Circle*)shape;
    printf("Drawing Circle with radius %d\n", circle->radius);
}

void drawSquare(struct Shape* shape) {
    struct Square* square = (struct Square*)shape;
    printf("Drawing Square with side %d\n", square->side);
}

struct Shape* createShape(char type) {
    if (type == 'C') {
        struct Circle* circle = (struct Circle*)malloc(sizeof(struct Circle));
        circle->shape.draw = drawCircle;
        circle->radius = rand() % 10;
        return (struct Shape*)circle;
    } else if (type == 'S') {
        struct Square* square = (struct Square*)malloc(sizeof(struct Square));
        square->shape.draw = drawSquare;
        square->side = rand() % 10;
        return (struct Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    struct Shape* shapes[10];
    for (int i = 0; i < 10; i++) {
        char type = (rand() % 2 == 0) ? 'C' : 'S';
        shapes[i] = createShape(type);
    }

    for (int i = 0; i < 10; i++) {
        shapes[i]->draw(shapes[i]);
    }

    for (int i = 0; i < 10; i++) {
        free(shapes[i]);
    }

    return 0;
}