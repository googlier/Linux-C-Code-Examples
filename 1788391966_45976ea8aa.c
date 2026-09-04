#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
        instance->instance = instance;
    }
    return instance;
}

void setData(Singleton* s, int newData) {
    s->data = newData;
}

int getData(Singleton* s) {
    return s->data;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (shapeType == 'S') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        Singleton* singleton = getInstance(42);
        printf("Singleton Data: %d\n", getData(singleton));
    } else {
        char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
        Shape* shape = createShape(shapeType);
        if (shape != NULL) {
            shape->draw();
        }
        free(shape);
    }

    return 0;
}