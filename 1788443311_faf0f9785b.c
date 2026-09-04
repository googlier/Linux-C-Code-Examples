#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Rectangle {
    Shape shape;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        static Circle circle = {{drawCircle}};
        return (Shape*)&circle;
    } else if (shapeType == 'R') {
        static Rectangle rectangle = {{drawRectangle}};
        return (Shape*)&rectangle;
    } else {
        return NULL;
    }
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void addObserver(Observer* observer) {
    static Observer* head = NULL;
    observer->next = head;
    head = observer;
}

void notifyObservers(int value) {
    Observer* observer = head;
    while (observer != NULL) {
        observer->update(value);
        observer = observer->next;
    }
}

void updateObserver(int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton Value: %d\n", singletonInstance->value);

    char randomShape = rand() % 2 == 0 ? 'C' : 'R';
    Shape* shape = createShape(randomShape);
    if (shape != NULL) {
        shape->draw();
    }

    Observer observer = {updateObserver, NULL};
    addObserver(&observer);
    notifyObservers(randomValue);

    return 0;
}