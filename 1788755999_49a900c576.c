#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define Singleton(type) \
type* getInstance() { \
    static type* instance = NULL; \
    if (instance == NULL) { \
        instance = (type*)malloc(sizeof(type)); \
    } \
    return instance; \
}

// Observer Pattern
typedef struct Observer {
    void (*update)(void);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)();
} Subject;

void Subject_attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void Subject_detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(o);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void Subject_notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update();
        current = current->next;
    }
}

// Problem: Implement a simple counter that notifies observers when it is incremented.

typedef struct Counter {
    int value;
    Subject subject;
    void (*increment)(Counter*);
} Counter;

void Counter_increment(Counter* c) {
    c->value++;
    Subject_notify(&c->subject);
}

Observer* createObserver(void (*update)(void)) {
    Observer* o = (Observer*)malloc(sizeof(Observer));
    o->update = update;
    o->next = NULL;
    return o;
}

void observerUpdate(void) {
    printf("Counter incremented to %d\n", getInstance(Counter)->value);
}

int main() {
    srand(time(0));
    Counter* counter = getInstance(Counter);
    counter->value = 0;

    Observer* o1 = createObserver(observerUpdate);
    Observer* o2 = createObserver(observerUpdate);

    Subject_attach(&counter->subject, o1);
    Subject_attach(&counter->subject, o2);

    for (int i = 0; i < 5; i++) {
        counter->increment(counter);
    }

    Subject_detach(&counter->subject, o1);
    counter->increment(counter);

    return 0;
}