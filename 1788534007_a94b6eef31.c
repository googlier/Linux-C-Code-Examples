#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void Singleton::setData(int data) {
    instance->data = data;
}

int Singleton::getData() {
    return instance->data;
}

// Bridge Pattern
struct DrawingAPI {
    virtual void drawCircle(int x, int y, int radius) = 0;
};

struct DrawingAPI1 : DrawingAPI {
    void drawCircle(int x, int y, int radius) override {
        printf("API1.circle at %d:%d radius %d\n", x, y, radius);
    }
};

struct DrawingAPI2 : DrawingAPI {
    void drawCircle(int x, int y, int radius) override {
        printf("API2.circle at %d:%d radius %d\n", x, y, radius);
    }
};

struct Shape {
    DrawingAPI* api;
    Shape(DrawingAPI* api) : api(api) {}
    virtual void draw() = 0;
};

struct CircleShape : Shape {
    int x, y, radius;
    CircleShape(DrawingAPI* api, int x, int y, int radius) : Shape(api), x(x), y(y), radius(radius) {}
    void draw() override {
        api->drawCircle(x, y, radius);
    }
};

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;
    DrawingAPI* api;
    if (choice == 1) {
        api = new DrawingAPI1();
    } else {
        api = new DrawingAPI2();
    }

    CircleShape* circle = new CircleShape(api, 5, 5, 10);
    circle->draw();

    Singleton* singleton = Singleton::getInstance();
    singleton->setData(42);
    printf("Singleton data: %d\n", singleton->getData());

    delete circle;
    delete api;

    return 0;
}