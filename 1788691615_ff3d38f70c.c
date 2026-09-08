#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
    struct Singleton() {
        value = 0;
    }
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        }
        return instance;
    }
    void setValue(int v) {
        value = v;
    }
    int getValue() {
        return value;
    }
};

struct Singleton* Singleton::instance = NULL;

// Factory Pattern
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
        } else {
            return NULL;
        }
    }
};

int main() {
    Singleton* singleton = Singleton::getInstance();
    singleton->setValue(10);
    printf("Singleton Value: %d\n", singleton->getValue());

    Shape* shape1 = ShapeFactory::getShape("CIRCLE");
    Shape* shape2 = ShapeFactory::getShape("SQUARE");

    shape1->draw();
    shape2->draw();

    delete shape1;
    delete shape2;

    return 0;
}