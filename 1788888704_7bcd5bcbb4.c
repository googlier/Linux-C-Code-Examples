#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE(x) ((x*)malloc(sizeof(x)))
#define DESTROY(x) (free(x))

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = INSTANCE(Singleton);
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* head;
    Observer* tail;
} Subject;

void attach(Subject* s, Observer* o) {
    if (s->head == NULL) {
        s->head = o;
        s->tail = o;
    } else {
        s->tail->next = o;
        s->tail = o;
    }
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->head;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == o) {
            if (previous == NULL) {
                s->head = current->next;
            } else {
                previous->next = current->next;
            }
            if (current == s->tail) {
                s->tail = previous;
            }
            current->next = NULL;
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->head;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

void updateObserver(Observer* o) {
    printf("Observer updated with data: %d\n", getInstance()->data);
}

// Main
int main() {
    srand(time(NULL));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->head = NULL;
    subject->tail = NULL;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = updateObserver;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = updateObserver;
    observer2->next = NULL;

    attach(subject, observer1);
    attach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100;
        notify(subject);
        sleep(1);
    }

    detach(subject, observer1);
    detach(subject, observer2);

    DESTROY(Observer, observer1);
    DESTROY(Observer, observer2);
    DESTROY(Subject, subject);

    return 0;
}