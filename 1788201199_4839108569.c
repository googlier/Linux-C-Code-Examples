#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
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

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)drawCircle;
    } else if (type == 'S') {
        return (Shape*)drawSquare;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Shape* shape = createShape('C');
    if (shape != NULL) {
        shape->draw();
    }

    shape = createShape('S');
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}