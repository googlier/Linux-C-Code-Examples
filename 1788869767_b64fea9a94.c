#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;

    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->value = rand() % 100;
        }
        return instance;
    }

    void setValue(int v) {
        instance->value = v;
    }

    int getValue() {
        return instance->value;
    }
};

struct Singleton* Singleton::instance = NULL;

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
    static Shape* getShape(const char* shapeType) {
        if (strcmp(shapeType, "CIRCLE") == 0) {
            return new Circle();
        } else if (strcmp(shapeType, "SQUARE") == 0) {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    srand(time(NULL));

    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Value: %d\n", singleton->getValue());

    Shape* shape = ShapeFactory::getShape("CIRCLE");
    shape->draw();

    shape = ShapeFactory::getShape("SQUARE");
    shape->draw();

    return 0;
}