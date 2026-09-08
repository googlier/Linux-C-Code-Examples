#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = rand() % 100;
        count++;
    }
    return instances;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    void (*draw)();
} Circle;

typedef struct Square {
    void (*draw)();
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "Circle") == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return (Shape*)circle;
    } else if (strcmp(type, "Square") == 0) {
        Square* square = (Square*)malloc(sizeof(Square));
        square->draw = drawSquare;
        return (Shape*)square;
    }
    return NULL;
}

// Problem: Generate a random shape and draw it

int main() {
    srand(time(0));
    char* shapes[] = {"Circle", "Square"};
    int randomShapeIndex = rand() % 2;

    Shape* shape = createShape(shapes[randomShapeIndex]);
    if (shape != NULL) {
        shape->draw();
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}