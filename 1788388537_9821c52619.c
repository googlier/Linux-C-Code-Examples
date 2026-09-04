#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_OBJECTS] = {NULL};
    static int count = 0;
    if (count < MAX_OBJECTS) {
        if (instance[count] == NULL) {
            instance[count] = (Singleton*)malloc(sizeof(Singleton));
            instance[count]->value = rand() % 100;
        }
        return instance[count++];
    }
    return NULL;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

typedef struct {
    void (*draw)();
} Shape;

Shape* createCircle() {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->draw = (void (*)())printf("Drawing Circle\n");
    return shape;
}

Shape* createSquare() {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->draw = (void (*)())printf("Drawing Square\n");
    return shape;
}

Factory factory[] = {createCircle, createSquare};

Shape* createShape(int type) {
    if (type >= 0 && type < 2) {
        return factory[type]();
    }
    return NULL;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int shapeType = rand() % 2;
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}