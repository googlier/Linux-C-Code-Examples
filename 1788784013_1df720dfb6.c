#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)malloc(sizeof(Circle));
    } else if (type == 'S') {
        return (Shape*)malloc(sizeof(Square));
    }
    return NULL;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->draw();
        free(shape);
    }

    return 0;
}