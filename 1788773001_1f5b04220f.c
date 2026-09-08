#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    struct Observer* observers;
    void (*attach)(struct Subject*, struct Observer*);
    void (*notify)(struct Subject*);
} Subject;

void Subject_attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void Subject_notify(Subject* s) {
    Observer* o = s->observers;
    while (o != NULL) {
        o->update(s->observers->instance->value);
        o = o->next;
    }
}

// Usage
int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;
    subject.attach = Subject_attach;
    subject.notify = Subject_notify;

    Observer observer1, observer2;
    observer1.next = NULL;
    observer2.next = NULL;

    observer1.update = (void (*)(int))printf;
    observer2.update = (void (*)(int))printf;

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    Subject_notify(&subject);

    return 0;
}