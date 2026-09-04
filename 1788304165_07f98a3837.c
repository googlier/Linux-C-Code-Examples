#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Subject*);
    Observer* next;
};

struct Subject {
    int state;
    Observer* observers;
};

void addObserver(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void notifyObservers(Subject* s) {
    Observer* o = s->observers;
    while (o) {
        o->update(s);
        o = o->next;
    }
}

void updateObserver(Subject* s) {
    printf("State changed to: %d\n", s->state);
}

// Problem: Generate a random number every second and notify observers

int main() {
    srand(time(NULL));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;

    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = updateObserver;
    observer->next = NULL;

    addObserver(subject, observer);

    while (1) {
        subject->state = rand() % 100;
        notifyObservers(subject);
        sleep(1);
    }

    free(subject);
    free(observer);

    return 0;
}