#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    static struct Database* instance;
    int data;

    Database() : data(rand()) {}
};

struct Database* Database::instance = NULL;

struct Database* getDatabaseInstance() {
    if (Database::instance == NULL) {
        Database::instance = new Database();
    }
    return Database::instance;
}

// Factory Method Design Pattern
enum ShapeType { CIRCLE, RECTANGLE };

struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() override {
        printf("Drawing Circle\n");
    }
};

struct Rectangle : public Shape {
    void draw() override {
        printf("Drawing Rectangle\n");
    }
};

struct ShapeFactory {
    virtual Shape* createShape() = 0;
};

struct CircleFactory : public ShapeFactory {
    Shape* createShape() override {
        return new Circle();
    }
};

struct RectangleFactory : public ShapeFactory {
    Shape* createShape() override {
        return new Rectangle();
    }
};

ShapeFactory* getShapeFactory(ShapeType type) {
    switch (type) {
        case CIRCLE:
            return new CircleFactory();
        case RECTANGLE:
            return new RectangleFactory();
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    struct Database* db = getDatabaseInstance();
    printf("Database Data: %d\n", db->data);

    // Factory Method Usage
    ShapeType shapeType = (ShapeType)(rand() % 2);
    ShapeFactory* shapeFactory = getShapeFactory(shapeType);
    Shape* shape = shapeFactory->createShape();
    shape->draw();

    return 0;
}