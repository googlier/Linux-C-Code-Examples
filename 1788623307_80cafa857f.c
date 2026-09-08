#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Logger {
    static Logger* instance;
    FILE* file;

    Logger(const char* filename) {
        file = fopen(filename, "w");
    }

    ~Logger() {
        if (file) fclose(file);
    }

    static Logger* getInstance(const char* filename) {
        if (!instance) {
            instance = new Logger(filename);
        }
        return instance;
    }

    void log(const char* message) {
        fprintf(file, "%s\n", message);
    }
};

Logger* Logger::instance = nullptr;

// Factory Design Pattern
enum ShapeType {
    CIRCLE,
    SQUARE
};

struct Shape {
    virtual void draw() = 0;
    virtual ~Shape() {}
};

struct Circle : Shape {
    void draw() override {
        Logger* logger = Logger::getInstance("log.txt");
        logger->log("Drawing Circle");
    }
};

struct Square : Shape {
    void draw() override {
        Logger* logger = Logger::getInstance("log.txt");
        logger->log("Drawing Square");
    }
};

class ShapeFactory {
public:
    static Shape* createShape(ShapeType type) {
        switch (type) {
            case CIRCLE:
                return new Circle();
            case SQUARE:
                return new Square();
            default:
                return nullptr;
        }
    }
};

int main() {
    srand(time(nullptr));
    Shape* shapes[5];
    for (int i = 0; i < 5; ++i) {
        shapes[i] = ShapeFactory::createShape(static_cast<ShapeType>(rand() % 2));
    }

    for (int i = 0; i < 5; ++i) {
        shapes[i]->draw();
        delete shapes[i];
    }

    return 0;
}