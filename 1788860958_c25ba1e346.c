#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} *singletonInstance = NULL;

struct Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singletonInstance->data = 0;
        singletonInstance->instance = singletonInstance;
    }
    return singletonInstance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observers, int data) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void observerUpdate(Observer* observer, int data) {
    printf("Observer received data: %d\n", data);
}

Observer* createObserver(Observer* next) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = observerUpdate;
    observer->next = next;
    return observer;
}

int main() {
    srand(time(NULL));

    // Singleton
    struct Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Singleton data: %d\n", singleton->data);

    // Factory
    char* shapeType = "circle";
    if (rand() % 2 == 0) {
        shapeType = "square";
    }
    Shape* shape = createShape(shapeType);
    shape->draw();

    // Observer
    Observer* observer1 = createObserver(NULL);
    Observer* observer2 = createObserver(observer1);
    notifyObservers(observer2, rand() % 100);

    return 0;
}