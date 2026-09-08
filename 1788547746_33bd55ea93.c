#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass struct Singleton
SingletonClass {
    int data;
    SingletonClass* instance;
};

SingletonClass* getInstance() {
    static SingletonClass instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape base;
    void draw();
} Circle;

typedef struct Square {
    Shape base;
    void draw();
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        static Circle circle = {{drawCircle}};
        return (Shape*)&circle;
    } else if (strcmp(shapeType, "Square") == 0) {
        static Square square = {{drawSquare}};
        return (Shape*)&square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    SingletonClass* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    Shape* shape = createShape("Circle");
    shape->draw();

    shape = createShape("Square");
    shape->draw();

    return 0;
}