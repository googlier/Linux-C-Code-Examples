#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)();
} Subject;

void attach(Observer* o, Subject* s) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Observer* o, Subject* s) {
    Observer* current = s->observers;
    Observer* prev = NULL;

    if (current == o) {
        s->observers = current->next;
        return;
    }

    while (current != NULL && current != o) {
        prev = current;
        current = current->next;
    }

    if (current == o) {
        prev->next = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update(s->value);
        current = current->next;
    }
}

void update(Observer* o, int value) {
    printf("Observer received: %d\n", value);
}

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
    void (*getInstance)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = 0;
        instance.instance = &instance;
        initialized = 1;
    }

    return instance.instance;
}

int main() {
    srand(time(0));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->value = 0;
    subject->observers = NULL;
    subject->attach = attach;
    subject->detach = detach;
    subject->notify = notify;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = update;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = update;
    observer2->next = NULL;

    attach(observer1, subject);
    attach(observer2, subject);

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    subject->value = singleton->value;
    subject->notify();

    detach(observer1, subject);
    detach(observer2, subject);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}