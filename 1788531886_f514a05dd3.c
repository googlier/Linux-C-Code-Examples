#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Logger {
    static Logger* getInstance() {
        if (instance == NULL) {
            instance = new Logger();
        }
        return instance;
    }

    void log(const char* message) {
        printf("Log: %s\n", message);
    }

private:
    static Logger* instance;
    Logger() {}
};

Logger* Logger::instance = NULL;

// Factory Design Pattern
struct Shape {
    virtual void draw() = 0;
    virtual ~Shape() {}
};

struct Circle : public Shape {
    void draw() override {
        Logger::getInstance()->log("Drawing Circle");
    }
};

struct Square : public Shape {
    void draw() override {
        Logger::getInstance()->log("Drawing Square");
    }
};

struct ShapeFactory {
    static Shape* createShape(char type) {
        switch (type) {
            case 'C': return new Circle();
            case 'S': return new Square();
            default: return NULL;
        }
    }
};

int main() {
    srand(time(0));
    char shapeType = 'C' + (rand() % 2);
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape) {
        shape->draw();
        delete shape;
    } else {
        Logger::getInstance()->log("Invalid shape type");
    }
    return 0;
}