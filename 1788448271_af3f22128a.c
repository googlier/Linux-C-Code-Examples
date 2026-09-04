#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern

typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update(s->value);
        current = current->next;
    }
}

void updateObserver(Observer* o, int newValue) {
    printf("Observer received: %d\n", newValue);
}

int main() {
    srand(time(NULL));

    Subject s;
    s.value = 0;
    s.observers = NULL;

    Observer o1;
    Observer o2;

    o1.update = updateObserver;
    o2.update = updateObserver;

    attach(&s, &o1);
    attach(&s, &o2);

    for (int i = 0; i < SIZE; i++) {
        s.value = rand() % 100;
        notify(&s);
        sleep(1);
    }

    return 0;
}