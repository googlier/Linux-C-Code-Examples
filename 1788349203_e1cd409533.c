#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Rectangle {
    Shape shape;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* shape = (Shape*)malloc(sizeof(Circle));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'R') {
        Shape* shape = (Shape*)malloc(sizeof(Rectangle));
        shape->draw = drawRectangle;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;

    Shape* shapes[5];
    for (int i = 0; i < 5; i++) {
        char shapeType = rand() % 2 == 0 ? 'C' : 'R';
        shapes[i] = createShape(shapeType);
    }

    for (int i = 0; i < 5; i++) {
        shapes[i]->draw();
    }

    free(singleton);
    for (int i = 0; i < 5; i++) {
        free(shapes[i]);
    }

    return 0;
}