#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance == NULL && instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100; // Random data initialization
        instance_count++;
    }

    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Square {
    Shape shape;
    int side;
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'c') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        circle->radius = rand() % 10;
        return (Shape*)circle;
    } else if (type == 's') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        square->side = rand() % 10;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Using Factory
    char shapeType;
    printf("Enter shape type (c for circle, s for square): ");
    scanf(" %c", &shapeType);
    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->draw();
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}