#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static struct Singleton* instance = NULL
#define GET_INSTANCE() (instance ? instance : (instance = malloc(sizeof(struct Singleton))))
#define DELETE_INSTANCE() (instance ? (free(instance), instance = NULL) : 0)

struct Singleton {
    int data;
};

// Factory Design Pattern
struct Shape {
    void (*draw)();
};

struct Circle {
    struct Shape base;
};

void drawCircle() {
    printf("Drawing a Circle\n");
}

struct Square {
    struct Shape base;
};

void drawSquare() {
    printf("Drawing a Square\n");
}

struct Shape* createShape(char type) {
    if (type == 'C') {
        struct Circle* circle = (struct Circle*)malloc(sizeof(struct Circle));
        circle->base.draw = drawCircle;
        return (struct Shape*)circle;
    } else if (type == 'S') {
        struct Square* square = (struct Square*)malloc(sizeof(struct Square));
        square->base.draw = drawSquare;
        return (struct Shape*)square;
    }
    return NULL;
}

// Observer Design Pattern
struct Observer {
    void (*update)();
    struct Observer* next;
};

struct Subject {
    struct Observer* head;
    int value;
};

void addObserver(struct Subject* subject, struct Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void notifyObservers(struct Subject* subject) {
    struct Observer* current = subject->head;
    while (current) {
        current->update(subject->value);
        current = current->next;
    }
}

void updateObserver1(int value) {
    printf("Observer 1 received value: %d\n", value);
}

void updateObserver2(int value) {
    printf("Observer 2 received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    SINGLETON_INSTANCE;
    instance->data = 42;

    struct Shape* shapes[2];
    shapes[0] = createShape('C');
    shapes[1] = createShape('S');

    shapes[0]->base.draw();
    shapes[1]->base.draw();

    DELETE_INSTANCE();

    struct Subject subject = { NULL, 0 };
    struct Observer observer1 = { updateObserver1, NULL };
    struct Observer observer2 = { updateObserver2, NULL };

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    subject.value = 10;
    notifyObservers(&subject);

    subject.value = 20;
    notifyObservers(&subject);

    free(shapes[0]);
    free(shapes[1]);

    return 0;
}