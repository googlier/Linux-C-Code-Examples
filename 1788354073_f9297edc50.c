#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char type) {
    if (type == 'c') {
        return (Shape*)drawCircle;
    } else if (type == 'r') {
        return (Shape*)drawRectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int randomNum = rand() % MAX_NUM;
    Singleton *singleton = getInstance(randomNum);
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType = (char)(rand() % 2) + 'c';
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}