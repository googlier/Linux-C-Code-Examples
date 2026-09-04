#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabase() {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Method Pattern
struct Shape {
    virtual void draw() = 0;
};

class Circle : public Shape {
    void draw() {
        printf("Drawing a circle\n");
    }
};

class Square : public Shape {
    void draw() {
        printf("Drawing a square\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(const std::string &shapeType) {
        if (shapeType == "CIRCLE") {
            return new Circle();
        } else if (shapeType == "SQUARE") {
            return new Square();
        } else {
            return NULL;
        }
    }
};

int main() {
    srand(time(0));
    struct Database* db = getDatabase();
    printf("Database data: %d\n", db->data);

    Shape* shape = ShapeFactory::createShape("CIRCLE");
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    shape = ShapeFactory::createShape("SQUARE");
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}