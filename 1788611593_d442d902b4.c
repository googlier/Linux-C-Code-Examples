#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory design pattern
enum ShapeType { CIRCLE, RECTANGLE };

struct Shape {
    virtual void draw() = 0;
};

class Circle : public Shape {
public:
    void draw() {
        printf("Drawing a circle\n");
    }
};

class Rectangle : public Shape {
public:
    void draw() {
        printf("Drawing a rectangle\n");
    }
};

Shape* createShape(enum ShapeType type) {
    switch (type) {
        case CIRCLE:
            return new Circle();
        case RECTANGLE:
            return new Rectangle();
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    enum ShapeType shapeType = (enum ShapeType)(rand() % 2);
    Shape* shape = createShape(shapeType);
    shape->draw();

    free(singleton);
    delete shape;

    return 0;
}