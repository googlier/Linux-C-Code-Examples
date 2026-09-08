#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = value;
    }
    return instance;
}

// Factory Method Design Pattern
struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() override {
        printf("Drawing Circle\n");
    }
};

struct Square : public Shape {
    void draw() override {
        printf("Drawing Square\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(char shapeType) {
        if (shapeType == 'C') {
            return new Circle();
        } else if (shapeType == 'S') {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(randomValue);

    printf("Singleton Value: %d\n", singleton->data);

    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = ShapeFactory::createShape(shapeType);
    shape->draw();

    free(singleton);
    free(shape);

    return 0;
}