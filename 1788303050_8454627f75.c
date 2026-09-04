#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
struct Shape {
    void (*draw)(void);
};

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

struct Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        struct Shape* circle = (struct Shape*)malloc(sizeof(struct Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (shapeType == 'S') {
        struct Shape* square = (struct Shape*)malloc(sizeof(struct Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    struct Shape* shape = createShape('C');
    shape->draw();
    free(shape);

    shape = createShape('S');
    shape->draw();
    free(shape);

    return 0;
}