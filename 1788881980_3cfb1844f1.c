#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw(void);
} Circle;

typedef struct Square {
    void draw(void);
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    Shape *shape;
    if (type == 'C') {
        shape = (Circle *)malloc(sizeof(Circle));
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape = (Square *)malloc(sizeof(Square));
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));
    
    // Singleton Pattern Usage
    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();
    printf("Singleton Data: %d\n", singleton1->data);
    printf("Singleton Data (same instance): %d\n", singleton2->data);
    printf("Singleton Address: %p\n", (void*)singleton1);
    printf("Singleton Address (same instance): %p\n", (void*)singleton2);
    
    // Factory Pattern Usage
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape *shape = createShape(shapeType);
    shape->draw();
    free(shape);
    
    return 0;
}