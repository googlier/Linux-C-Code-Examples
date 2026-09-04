#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;

    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*) malloc(sizeof(struct Singleton));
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
        }
        return NULL;
    }
};

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Value: %d\n", singleton->getValue());
    singleton->setValue(rand() % 100);
    printf("Updated Singleton Value: %d\n", singleton->getValue());

    // Factory Pattern Usage
    const char* shapeType = "CIRCLE";
    if (strcmp(shapeType, "SQUARE") == 0) {
        shapeType = "SQUARE";
    }
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}