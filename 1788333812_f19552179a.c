#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    Observer* observers;
    int value;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == o) {
            if (previous == NULL) {
                s->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(o);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update(current, s->value);
        current = current->next;
    }
}

void update(Observer* o, int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(0));
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;
    subject->value = 0;
    subject->attach = attach;
    subject->detach = detach;
    subject->notify = notify;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->next = NULL;
    observer1->update = update;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->next = NULL;
    observer2->update = update;

    subject->attach(subject, observer1);
    subject->attach(subject, observer2);

    subject->value = rand() % 100;
    subject->notify(subject);

    subject->detach(subject, observer1);
    subject->notify(subject);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}