#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer pattern implementation
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers;
    int state;
    void (*attach)(struct Subject *, Observer *);
    void (*detach)(struct Subject *, Observer *);
    void (*notify)(struct Subject *);
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *previous = NULL;
    while (current != NULL) {
        if (current == o) {
            if (previous == NULL) {
                s->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(s->state);
        current = current->next;
    }
}

void update(Observer *o, int state) {
    printf("Observer updated with state: %d\n", state);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0, attach, detach, notify};
    Observer observers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        observers[i].next = NULL;
        observers[i].update = update;
    }

    for (int i = 0; i < SIZE; i++) {
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    for (int i = 0; i < SIZE; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}