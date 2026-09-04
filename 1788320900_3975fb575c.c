#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Design Pattern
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
    static Shape* getShape(const std::string& shapeType) {
        if (shapeType == "CIRCLE") {
            return new Circle();
        } else if (shapeType == "SQUARE") {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    srand(time(0));

    // Using Singleton
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    singleton->data = 42;
    struct Singleton* anotherSingleton = getInstance();
    printf("Another Singleton Data: %d\n", anotherSingleton->data);

    // Using Factory
    std::string shapeType = rand() % 2 == 0 ? "CIRCLE" : "SQUARE";
    Shape* shape = ShapeFactory::getShape(shapeType);
    shape->draw();

    return 0;
}