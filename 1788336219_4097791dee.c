#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers;
    int value;
} Subject;

void addObserver(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void removeObserver(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notifyObservers(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(s->value);
        current = current->next;
    }
}

void updateObserver(Observer *o, int value) {
    printf("Received update with value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject s = {NULL, 0};
    Observer o1 = {NULL, updateObserver};
    Observer o2 = {NULL, updateObserver};

    addObserver(&s, &o1);
    addObserver(&s, &o2);

    for (int i = 0; i < 5; i++) {
        s.value = rand() % 100;
        notifyObservers(&s);
    }

    removeObserver(&s, &o1);

    for (int i = 0; i < 5; i++) {
        s.value = rand() % 100;
        notifyObservers(&s);
    }

    return 0;
}