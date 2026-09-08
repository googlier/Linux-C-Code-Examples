#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Method Pattern
struct Shape {
    void (*draw)(struct Shape*);
};

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape* shape) {
    printf("Drawing Square\n");
}

struct Shape* createShape(char type) {
    if (type == 'C') {
        struct Shape* shape = (struct Shape*)malloc(sizeof(struct Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'S') {
        struct Shape* shape = (struct Shape*)malloc(sizeof(struct Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    struct Singleton* singleton = getInstance();
    singleton->value = 42;
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Method Usage
    char shapeType = 'C' + rand() % 2; // Randomly choose 'C' or 'S'
    struct Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw(shape);
        free(shape);
    }

    return 0;
}