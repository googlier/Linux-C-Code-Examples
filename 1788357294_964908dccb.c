#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    Observer* next;
    void (*update)(Observer*, int);
};

struct Subject {
    Observer* observers;
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*, int);
};

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == o) {
            if (previous == NULL) {
                s->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* s, int value) {
    Observer* observer = s->observers;
    while (observer != NULL) {
        observer->update(observer, value);
        observer = observer->next;
    }
}

void update(Observer* o, int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject s = {NULL, attach, detach, notify};
    Observer o1 = {NULL, update};
    Observer o2 = {NULL, update};

    attach(&s, &o1);
    attach(&s, &o2);

    for (int i = 0; i < 5; i++) {
        notify(&s, rand() % 100);
    }

    detach(&s, &o1);
    notify(&s, rand() % 100);

    return 0;
}