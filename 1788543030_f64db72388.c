#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers;
    int value;
} Subject;

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current) {
        current->update(s->value);
        current = current->next;
    }
}

void addObserver(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void removeObserver(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *previous = NULL;
    while (current) {
        if (current == o) {
            if (previous) previous->next = current->next;
            else s->observers = current->next;
            break;
        }
        previous = current;
        current = current->next;
    }
}

// Observer implementation
void display(int value) {
    printf("Value changed to: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject s = {NULL, 0};
    Observer o1 = {NULL, display};
    Observer o2 = {NULL, display};

    addObserver(&s, &o1);
    addObserver(&s, &o2);

    for (int i = 0; i < 10; i++) {
        s.value = rand() % 100;
        notify(&s);
        sleep(1);
    }

    removeObserver(&s, &o1);
    removeObserver(&s, &o2);

    return 0;
}