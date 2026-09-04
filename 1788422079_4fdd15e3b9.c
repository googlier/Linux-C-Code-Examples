#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    int value;
} Shape;

Shape* createCircle(int value) {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->value = value;
    return circle;
}

Shape* createSquare(int value) {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->value = value;
    return square;
}

typedef Shape* (*ShapeFactory)(int);

Shape* createShape(char type, int value) {
    static ShapeFactory factories[256] = {0};
    if (!factories['C']) {
        factories['C'] = createCircle;
    }
    if (!factories['S']) {
        factories['S'] = createSquare;
    }
    return factories[type](value);
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

void addObserver(Observer** head, int value) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->value = value;
    newObserver->next = *head;
    *head = newObserver;
}

void removeObserver(Observer** head, int value) {
    Observer* current = *head;
    Observer* previous = NULL;
    while (current) {
        if (current->value == value) {
            if (previous) {
                previous->next = current->next;
            } else {
                *head = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current) {
        printf("Observer %d received value: %d\n", current->value, value);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));
    char shapeType;
    int value = rand() % 100;
    shapeType = rand() % 2 ? 'C' : 'S';
    Shape* shape = createShape(shapeType, value);
    printf("Created %s with value: %d\n", shapeType == 'C' ? "Circle" : "Square", shape->value);
    free(shape);

    Observer* observers = NULL;
    addObserver(&observers, 1);
    addObserver(&observers, 2);
    addObserver(&observers, 3);

    notifyObservers(observers, value);

    removeObserver(&observers, 2);

    notifyObservers(observers, value);

    while (observers) {
        Observer* temp = observers;
        observers = observers->next;
        free(temp);
    }

    return 0;
}