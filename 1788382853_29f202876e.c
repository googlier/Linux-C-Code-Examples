#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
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
    static Shape* getShape(const char *shapeType) {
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

    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    const char *shapeType = "CIRCLE";
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}