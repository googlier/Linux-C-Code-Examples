#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void (*draw)(void);
} Circle;

typedef struct Rectangle {
    void (*draw)(void);
} Rectangle;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return (Shape*)circle;
    } else if (strcmp(shapeType, "rectangle") == 0) {
        Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->draw = drawRectangle;
        return (Shape*)rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Example
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Example
    Shape* shape = createShape("circle");
    if (shape != NULL) {
        shape->draw();
    }

    shape = createShape("rectangle");
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}