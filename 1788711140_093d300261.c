#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int state;
    Observer* head;
};

void notifyObservers(Subject* s) {
    Observer* current = s->head;
    while (current) {
        current->update(current, s->state);
        current = current->next;
    }
}

void attach(Subject* s, Observer* o) {
    o->next = s->head;
    s->head = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->head;
    Observer* prev = NULL;
    while (current) {
        if (current == o) {
            if (prev) prev->next = o->next;
            else s->head = o->next;
            break;
        }
        prev = current;
        current = current->next;
    }
}

void observerUpdate(Observer* o, int state) {
    printf("Observer state updated to: %d\n", state);
}

void subjectStateChange(Subject* s, int newState) {
    s->state = newState;
    notifyObservers(s);
}

int main() {
    Subject s;
    s.state = 0;
    s.head = NULL;

    Observer o1;
    Observer o2;
    o1.update = observerUpdate;
    o2.update = observerUpdate;

    attach(&s, &o1);
    attach(&s, &o2);

    subjectStateChange(&s, 1);
    subjectStateChange(&s, 2);

    detach(&s, &o1);

    subjectStateChange(&s, 3);

    return 0;
}