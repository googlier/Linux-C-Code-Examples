#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern implementation
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % ARRAY_SIZE;
    }
    return instance.instance;
}

// Factory pattern implementation
struct Shape {
    void (*draw)();
};

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

struct Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        static struct Shape circle = {drawCircle};
        return &circle;
    } else if (shapeType == 'S') {
        static struct Shape square = {drawSquare};
        return &square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Using Singleton pattern
    struct Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Using Factory pattern
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    struct Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}