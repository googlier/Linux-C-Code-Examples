#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton *instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100; // Random data initialization
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Pattern
enum ShapeType {
    SHAPE_CIRCLE,
    SHAPE_RECTANGLE
};

struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
};

struct Rectangle : public Shape {
    void draw() {
        printf("Drawing Rectangle\n");
    }
};

class ShapeFactory {
public:
    static Shape* createShape(enum ShapeType type) {
        switch(type) {
            case SHAPE_CIRCLE:
                return new Circle();
            case SHAPE_RECTANGLE:
                return new Rectangle();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(NULL));

    // Singleton Usage
    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);
    freeInstance();

    // Factory Usage
    enum ShapeType shapeType = rand() % 2 == 0 ? SHAPE_CIRCLE : SHAPE_RECTANGLE;
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}