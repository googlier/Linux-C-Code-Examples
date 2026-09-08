#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Observer pattern implementation

typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
    void (*attach)(Observer *);
    void (*detach)(Observer *);
    void (*notify)(int);
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *previous = NULL;

    if (current == o) {
        s->observers = current->next;
        return;
    }

    while (current != NULL && current != o) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return;
    }

    previous->next = current->next;
}

void notify(Subject *s, int newData) {
    s->data = newData;
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(s->data);
        current = current->next;
    }
}

// Subject and Observer for random number generation

void update(Observer *o, int data) {
    printf("Observer received new data: %d\n", data);
}

Subject randSubject;

Observer obs1 = {update, NULL};
Observer obs2 = {update, NULL};

int main() {
    srand(time(NULL));
    randSubject.attach(&obs1);
    randSubject.attach(&obs2);

    for (int i = 0; i < 5; i++) {
        notify(&randSubject, rand() % MAX);
        sleep(1);
    }

    return 0;
}