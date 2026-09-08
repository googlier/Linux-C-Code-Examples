#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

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
            free(o);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

Subject s = {NULL, attach, detach, notify};

void update(void* o) {
    printf("Updated\n");
}

int main() {
    srand(time(NULL));
    int randomEvent = rand() % 2;
    if (randomEvent == 0) {
        s.notify(&s);
    }
    return 0;
}