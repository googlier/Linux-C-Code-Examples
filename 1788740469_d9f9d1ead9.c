#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
enum ShapeType {
    CIRCLE,
    SQUARE,
    RECTANGLE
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

struct Rectangle : public Shape {
    void draw() {
        printf("Drawing Rectangle\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(enum ShapeType shapeType) {
        switch (shapeType) {
            case CIRCLE:
                return new Circle();
            case SQUARE:
                return new Square();
            case RECTANGLE:
                return new Rectangle();
            default:
                printf("Unknown shape type\n");
                exit(1);
        }
    }
};

int main() {
    srand(time(NULL));

    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    enum ShapeType randomShapeType = (enum ShapeType)(rand() % 3);
    Shape* shape = ShapeFactory::createShape(randomShapeType);
    shape->draw();

    delete shape;
    return 0;
}