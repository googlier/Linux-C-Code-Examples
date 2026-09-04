#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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
    static Shape* createShape(char type) {
        if (type == 'C') return new Circle();
        if (type == 'S') return new Square();
        return NULL;
    }
};

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Method Pattern Usage
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    struct Shape* shape = ShapeFactory::createShape(shapeType);
    shape->draw();

    return 0;
}