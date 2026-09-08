#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
enum ShapeType { CIRCLE, RECTANGLE };

struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() override {
        printf("Drawing Circle\n");
    }
};

struct Rectangle : public Shape {
    void draw() override {
        printf("Drawing Rectangle\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(enum ShapeType type) {
        switch (type) {
            case CIRCLE: return new Circle();
            case RECTANGLE: return new Rectangle();
            default: return NULL;
        }
    }
};

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    enum ShapeType shapeType = rand() % 2;
    Shape* shape = ShapeFactory::createShape(shapeType);
    shape->draw();
    delete shape;

    return 0;
}