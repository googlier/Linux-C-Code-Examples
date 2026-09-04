#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonInstance(className) \
    static className *instance = NULL; \
    static className* getInstance() { \
        if (instance == NULL) { \
            instance = new className(); \
        } \
        return instance; \
    }

class Database {
public:
    SingletonInstance(Database)

    void connect() {
        printf("Database connected\n");
    }

    void disconnect() {
        printf("Database disconnected\n");
    }

private:
    Database() {}
};

// Factory Pattern
class Shape {
public:
    virtual void draw() = 0;
};

class Circle : public Shape {
public:
    void draw() {
        printf("Drawing Circle\n");
    }
};

class Square : public Shape {
public:
    void draw() {
        printf("Drawing Square\n");
    }
};

class ShapeFactory {
public:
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
    srand(time(0));

    // Singleton Pattern Usage
    Database::getInstance()->connect();
    Database::getInstance()->disconnect();

    // Factory Pattern Usage
    const char* shapes[2] = {"CIRCLE", "SQUARE"};
    int shapeIndex = rand() % 2;
    Shape* shape = ShapeFactory::getShape(shapes[shapeIndex]);
    shape->draw();

    return 0;
}