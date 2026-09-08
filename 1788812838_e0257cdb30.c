#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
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

void update_state(Subject *s, int new_state) {
    s->state = new_state;
    notify(s);
}

void observer_update(int new_state) {
    printf("Observer received new state: %d\n", new_state);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer = {observer_update, NULL};

    attach(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        update_state(&subject, rand() % 100);
        sleep(1);
    }

    detach(&subject, &observer);

    return 0;
}