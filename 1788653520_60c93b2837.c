#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer *, int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(current, s->value);
        current = current->next;
    }
}

void add_observer(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void remove_observer(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            return;
        }
        prev = current;
        current = current->next;
    }
}

void observer_update(Observer *o, int value) {
    printf("Observer received value: %d\n", value);
}

void subject_set_value(Subject *s, int value) {
    s->value = value;
    notify(s);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer = {observer_update, NULL};

    add_observer(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        int random_value = rand() % MAX_NUM;
        subject_set_value(&subject, random_value);
        sleep(1);
    }

    remove_observer(&subject, &observer);

    return 0;
}