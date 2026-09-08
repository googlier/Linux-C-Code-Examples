#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static struct Singleton* instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int value) {
    getInstance()->data = value;
}

int getData() {
    return getInstance()->data;
}

// Factory Design Pattern
enum ShapeType {
    CIRCLE,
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

struct Rectangle : public Shape {
    void draw() {
        printf("Drawing Rectangle\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(enum ShapeType type) {
        switch(type) {
            case CIRCLE:
                return new Circle();
            case RECTANGLE:
                return new Rectangle();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    setData(randomValue);
    printf("Random Value: %d\n", getData());

    enum ShapeType shapeType = (enum ShapeType) (rand() % 2);
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}