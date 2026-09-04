#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
enum ShapeType {
    CIRCLE,
    SQUARE
};

struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
};

struct Square : public Shape {
    void draw() {
        printf("Drawing Square\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(ShapeType type) {
        switch (type) {
            case CIRCLE:
                return new Circle();
            case SQUARE:
                return new Square();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(0));

    // Use Singleton
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Use Factory
    enum ShapeType type = (enum ShapeType)(rand() % 2);
    Shape* shape = ShapeFactory::createShape(type);
    shape->draw();

    // Clean up
    delete shape;

    return 0;
}