#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static struct Singleton {
    int data;
} *instance = NULL;

struct Singleton* getInstance(int data) {
    if(instance == NULL) {
        if(MAX_INSTANCE-- > 0) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = data;
        }
    }
    return instance;
}

// Factory Design Pattern
struct Shape {
    void (*draw)();
};

struct Circle {
    struct Shape shape;
    int radius;
};

struct Rectangle {
    struct Shape shape;
    int width;
    int height;
};

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawRectangle() {
    printf("Drawing a Rectangle\n");
}

struct Shape* createCircle(int radius) {
    struct Circle *circle = (struct Circle*)malloc(sizeof(struct Circle));
    circle->shape.draw = drawCircle;
    circle->radius = radius;
    return (struct Shape*)circle;
}

struct Shape* createRectangle(int width, int height) {
    struct Rectangle *rectangle = (struct Rectangle*)malloc(sizeof(struct Rectangle));
    rectangle->shape.draw = drawRectangle;
    rectangle->width = width;
    rectangle->height = height;
    return (struct Shape*)rectangle;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    struct Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    int choice = rand() % 2;
    struct Shape* shape;
    if(choice == 0) {
        shape = createCircle(rand() % 10);
    } else {
        shape = createRectangle(rand() % 10, rand() % 10);
    }
    shape->draw();
    return 0;
}