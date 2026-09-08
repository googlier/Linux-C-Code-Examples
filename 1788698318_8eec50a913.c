#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* getShape(char type) {
    Shape* shape = NULL;
    if (type == 'C') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (type == 'R') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawRectangle;
    }
    return shape;
}

// Observer pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers[SIZE];
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject, int data) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(data);
    }
}

void update(Observer* observer, int data) {
    printf("Received update: %d\n", data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Shape* shape = getShape('C');
    shape->draw();
    free(shape);

    Subject subject;
    subject.count = 0;

    Observer observer;
    observer.update = update;

    addObserver(&subject, &observer);

    notifyObservers(&subject, 42);

    return 0;
}