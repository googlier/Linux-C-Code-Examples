#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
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

    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    std::string shapeType = "CIRCLE"; // Randomly choose either "CIRCLE" or "SQUARE"
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}