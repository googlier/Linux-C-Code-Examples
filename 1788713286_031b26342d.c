#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* getInstance();
};

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100; // Random initial data
    }
    return instance;
}

// Factory Method Design Pattern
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
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    const char* shapeType = "CIRCLE"; // Randomly choose between CIRCLE and SQUARE
    struct Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}