#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Observer Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
} Subject;

Subject* create_subject() {
    Subject *s = (Subject*) malloc(sizeof(Subject));
    s->state = 0;
    s->observers = NULL;
    return s;
}

Observer* create_observer() {
    Observer *o = (Observer*) malloc(sizeof(Observer));
    o->value = 0;
    o->next = NULL;
    return o;
}

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;

    if (current == o) {
        s->observers = current->next;
        free(current);
        return;
    }

    while (current != NULL && current != o) {
        prev = current;
        current = current->next;
    }

    if (current == o) {
        prev->next = current->next;
        free(current);
    }
}

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->value = s->state;
        current = current->next;
    }
}

void set_state(Subject *s, int state) {
    s->state = state;
    notify(s);
}

// Problem: Implement a simple producer-consumer problem using the Observer pattern

int main() {
    srand(time(NULL));

    Subject *s = create_subject();
    Observer *obs1 = create_observer();
    Observer *obs2 = create_observer();

    attach(s, obs1);
    attach(s, obs2);

    for (int i = 0; i < MAX; i++) {
        int value = rand() % 100;
        set_state(s, value);
        printf("Producer produced: %d\n", value);
        printf("Consumer 1 observed: %d\n", obs1->value);
        printf("Consumer 2 observed: %d\n", obs2->value);
    }

    detach(s, obs1);
    detach(s, obs2);

    free(s);
    free(obs1);
    free(obs2);

    return 0;
}