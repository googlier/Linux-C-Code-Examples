#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *head;
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->head;
    s->head = o;
}

void notify(Subject *s, int value) {
    Observer *o = s->head;
    while (o != NULL) {
        o->update(value);
        o = o->next;
    }
}

void updateObserver(Observer *o, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL};
    Observer observer1 = {updateObserver, NULL};
    Observer observer2 = {updateObserver, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    notify(&subject, getInstance()->data);

    return 0;
}