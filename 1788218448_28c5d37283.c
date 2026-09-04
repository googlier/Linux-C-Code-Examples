#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*generate)();
} Shape;

void generateCircle() {
    printf("Generating Circle\n");
}

void generateSquare() {
    printf("Generating Square\n");
}

Shape* createShape(int shapeType) {
    Shape* shape;
    switch (shapeType) {
        case 1:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->generate = generateCircle;
            break;
        case 2:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->generate = generateSquare;
            break;
        default:
            shape = NULL;
    }
    return shape;
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

typedef struct {
    Observer** observers;
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers = realloc(subject->observers, (subject->count + 1) * sizeof(Observer*));
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject, int data) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(data);
    }
}

void updateObserver(Observer* observer, int data) {
    printf("Observer received: %d\n", data);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    int shapeType = rand() % 2 + 1;
    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->generate();
        free(shape);
    }

    // Observer Pattern Usage
    Subject subject;
    subject.observers = NULL;
    subject.count = 0;
    Observer observer = {updateObserver};
    addObserver(&subject, &observer);
    notifyObservers(&subject, singleton->data);

    return 0;
}