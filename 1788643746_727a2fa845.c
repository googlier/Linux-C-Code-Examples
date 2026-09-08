#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern implementation
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % SIZE;
    }
    return instance;
}

// Factory pattern implementation
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'S') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

// Observer pattern implementation
typedef struct Observer {
    void (*update)(void);
    struct Observer* next;
} Observer;

void updateData(void) {
    Singleton* singleton = getInstance();
    printf("Data updated: %d\n", singleton->data);
}

Observer* createObserver(void) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = updateData;
    observer->next = NULL;
    return observer;
}

void addObserver(Observer** head, Observer* newObserver) {
    if (*head == NULL) {
        *head = newObserver;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

void notifyObservers(Observer* head) {
    Observer* current = head;
    while (current != NULL) {
        current->update();
        current = current->next;
    }
}

int main(void) {
    srand(time(NULL));

    // Singleton pattern usage
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory pattern usage
    Shape* circle = createShape('C');
    Shape* square = createShape('S');
    circle->draw();
    square->draw();

    // Observer pattern usage
    Observer* observer1 = createObserver();
    Observer* observer2 = createObserver();
    addObserver(&observer1, observer2);
    notifyObservers(observer1);

    // Clean up
    free(singleton);
    free(circle);
    free(square);
    free(observer1);
    free(observer2);

    return 0;
}