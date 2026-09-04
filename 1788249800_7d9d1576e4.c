#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Pattern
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
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    const std::string shapeType = "CIRCLE";
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}