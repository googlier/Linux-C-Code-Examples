#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct {
    Observer* head;
} Subject;

void attach(Subject* subject, void (*update)(int)) {
    Observer* newObserver = malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = subject->head;
    subject->head = newObserver;
}

void notify(Subject* subject, int value) {
    Observer* observer = subject->head;
    while (observer != NULL) {
        observer->update(value);
        observer = observer->next;
    }
}

void observer1(int value) {
    printf("Observer 1: %d\n", value);
}

void observer2(int value) {
    printf("Observer 2: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.head = NULL;

    attach(&subject, observer1);
    attach(&subject, observer2);

    int randomValue = getInstance()->data;
    notify(&subject, randomValue);

    return 0;
}