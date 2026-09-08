#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void notifyObservers(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(s->data);
        current = current->next;
    }
}

void addObserver(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void updateObserver(Observer *o, int data) {
    printf("Observer received data: %d\n", data);
}

// Problem: Implement a simple publisher-subscriber system using the observer pattern
int main() {
    srand(time(0));
    Subject s = {0, NULL};
    Observer o1 = {updateObserver, NULL};
    Observer o2 = {updateObserver, NULL};

    addObserver(&s, &o1);
    addObserver(&s, &o2);

    for (int i = 0; i < 5; i++) {
        s.data = rand() % 100;
        notifyObservers(&s);
    }

    return 0;
}