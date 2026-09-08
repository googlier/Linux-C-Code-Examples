#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->value = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Factory Pattern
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
    struct Shape* shape = (struct Shape*)malloc(sizeof(struct Shape));
    if (shape != NULL) {
        if (type == 'C') {
            shape->draw = drawCircle;
        } else if (type == 'S') {
            shape->draw = drawSquare;
        }
    }
    return shape;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    char shapeType = (char)(rand() % 2 + 67); // Randomly choose 'C' or 'S'
    struct Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}