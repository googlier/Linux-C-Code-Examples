#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* head;
} Subject;

void addObserver(Subject* s, Observer* o) {
    o->next = s->head;
    s->head = o;
}

int notifyObservers(Subject* s) {
    Observer* temp = s->head;
    while (temp) {
        s->state = temp->update(s->state);
        temp = temp->next;
    }
    return s->state;
}

int updateObserver1(int state) {
    return state + 1;
}

int updateObserver2(int state) {
    return state * 2;
}

// Problem: Implement a simple counter that increments by 1 each second and doubles the value every 5 seconds using the Observer Pattern

int main() {
    srand(time(0));
    Subject s = {0, NULL};
    Observer o1 = {updateObserver1, NULL};
    Observer o2 = {updateObserver2, NULL};

    addObserver(&s, &o1);
    addObserver(&s, &o2);

    int interval = 1;
    while (1) {
        s.state += interval;
        if (interval % 5 == 0) {
            s.state = notifyObservers(&s);
        }
        printf("Counter: %d\n", s.state);
        sleep(interval);
        interval = (interval == 1) ? 5 : 1;
    }

    return 0;
}