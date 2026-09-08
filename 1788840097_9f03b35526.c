#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
} Subject;

void addObserver(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void notifyObservers(Subject *s) {
    Observer *o = s->observers;
    while (o != NULL) {
        o->update(s->state);
        o = o->next;
    }
}

void update(int value) {
    printf("Observer updated with value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);

    Subject *subject = (Subject*)malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;

    Observer o1 = {1, update, NULL};
    Observer o2 = {2, update, NULL};

    addObserver(subject, &o1);
    addObserver(subject, &o2);

    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100;
        notifyObservers(subject);
        sleep(1);
    }

    return 0;
}