#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL && instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    int data;
    Observer* head;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->head;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(observer);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject, int data) {
    subject->data = data;
    Observer* current = subject->head;
    while (current != NULL) {
        current->update(current, subject->data);
        current = current->next;
    }
}

void update(Observer* observer, int data) {
    printf("Observer %d received data: %d\n", observer->id, data);
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Subject subject;
    subject.head = NULL;

    Observer observer1;
    observer1.id = 1;
    observer1.update = update;
    attach(&subject, &observer1);

    Observer observer2;
    observer2.id = 2;
    observer2.update = update;
    attach(&subject, &observer2);

    notify(&subject, data);

    detach(&subject, &observer1);
    notify(&subject, data);

    return 0;
}