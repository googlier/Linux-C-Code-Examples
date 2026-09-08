#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static struct Singleton *instance = NULL

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    if(instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(int choice) {
    if(choice == 1) {
        return (Shape*)malloc(sizeof(Circle));
    } else {
        return (Shape*)malloc(sizeof(Square));
    }
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Usage
    int choice = rand() % 2 + 1;
    Shape* shape = createShape(choice);
    shape->draw();

    return 0;
}