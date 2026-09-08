#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
class Singleton {
    private:
        static Singleton* instance;
        int data;
    private:
        Singleton() {
            data = rand() % 100;
        }
    public:
        static Singleton* getInstance() {
            if (instance == NULL) {
                instance = new Singleton();
            }
            return instance;
        }
        int getData() {
            return data;
        }
};

Singleton* Singleton::instance = NULL;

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
    Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->getData());

    Shape* circle = ShapeFactory::getShape("CIRCLE");
    circle->draw();

    Shape* square = ShapeFactory::getShape("SQUARE");
    square->draw();

    delete circle;
    delete square;

    return 0;
}