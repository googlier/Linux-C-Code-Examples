#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Observer Pattern

// Subject
typedef struct {
    int state;
    void (*update)();
} Subject;

// Concrete Subject
typedef struct {
    Subject s;
    int data[MAX];
    int count;
} ConcreteSubject;

void ConcreteSubject_update(Subject *s) {
    ConcreteSubject *c = (ConcreteSubject *)s;
    for (int i = 0; i < c->count; i++) {
        printf("Observer %d: Data updated to %d\n", i, c->data[i]);
    }
}

void ConcreteSubject_notify(ConcreteSubject *c) {
    c->s.update(&c->s);
}

void ConcreteSubject_addData(ConcreteSubject *c, int value) {
    if (c->count < MAX) {
        c->data[c->count++] = value;
        ConcreteSubject_notify(c);
    }
}

// Observer
typedef struct {
    void (*update)();
} Observer;

// Concrete Observer
typedef struct {
    Observer o;
    int id;
} ConcreteObserver;

void ConcreteObserver_update(Observer *o) {
    ConcreteObserver *co = (ConcreteObserver *)o;
    printf("Observer %d: Update received\n", co->id);
}

// Client
int main() {
    srand(time(NULL));

    ConcreteSubject subject;
    subject.s.update = ConcreteSubject_update;
    subject.count = 0;

    ConcreteObserver observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].o.update = ConcreteObserver_update;
        observers[i].id = i;
    }

    for (int i = 0; i < 10; i++) {
        ConcreteSubject_addData(&subject, rand() % 100);
    }

    return 0;
}