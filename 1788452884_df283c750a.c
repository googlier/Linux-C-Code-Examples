#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer {
    struct Observer *next;
    void (*update)(struct Observer *, int);
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void subject_attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void subject_detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *previous = NULL;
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

void subject_notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(current, s->value);
        current = current->next;
    }
}

void observer_update(Observer *o, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = observer_update;
        subject_attach(&subject, &observers[i]);
    }
    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        subject_notify(&subject);
    }
    for (int i = 0; i < 5; i++) {
        subject_detach(&subject, &observers[i]);
    }
    return 0;
}