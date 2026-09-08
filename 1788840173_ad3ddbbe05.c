#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void*);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
} Subject;

void Subject_addObserver(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void Subject_notify(Subject* s) {
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(s);
    }
}

// Concrete Subject
typedef struct ConcreteSubject {
    Subject subj;
    int state;
} ConcreteSubject;

void ConcreteSubject_setState(ConcreteSubject* cs, int newState) {
    if (cs->state != newState) {
        cs->state = newState;
        Subject_notify(&cs->subj);
    }
}

// Concrete Observer
typedef struct ConcreteObserver {
    void* data;
} ConcreteObserver;

void ConcreteObserver_update(void* obj) {
    ConcreteObserver* co = (ConcreteObserver*)obj;
    printf("Observer received update: %d\n", *(int*)co->data);
}

int main() {
    srand(time(NULL));

    ConcreteSubject cs;
    cs.subj.count = 0;

    int data1 = rand() % 100;
    int data2 = rand() % 100;

    ConcreteObserver o1 = {.data = &data1};
    ConcreteObserver o2 = {.data = &data2};

    Subject_addObserver(&cs.subj, (Observer*)&o1);
    Subject_addObserver(&cs.subj, (Observer*)&o2);

    ConcreteSubject_setState(&cs, 10);
    ConcreteSubject_setState(&cs, 20);

    return 0;
}