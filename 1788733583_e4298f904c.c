#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory design pattern
struct Shape {
    void (*draw)(void);
};

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

struct Shape* createShape(char type) {
    if (type == 'C') {
        return (struct Shape*)malloc(sizeof(struct Shape));
    } else if (type == 'S') {
        return (struct Shape*)malloc(sizeof(struct Shape));
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    struct Shape* shape = createShape('C');
    shape->draw = drawCircle;
    shape->draw();

    shape = createShape('S');
    shape->draw = drawSquare;
    shape->draw();

    free(shape);

    return 0;
}