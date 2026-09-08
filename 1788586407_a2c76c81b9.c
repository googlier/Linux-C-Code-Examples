#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = (Singleton*)malloc(sizeof(Singleton));
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void (*draw)(void);
} Circle;

typedef struct Square {
    void (*draw)(void);
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    Shape* shape;
    if (type == 'C') {
        shape = (Shape*)malloc(sizeof(Circle));
        ((Circle*)shape)->draw = drawCircle;
    } else if (type == 'S') {
        shape = (Shape*)malloc(sizeof(Square));
        ((Square*)shape)->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    char type = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(type);
    shape->draw();

    free(shape);

    return 0;
}