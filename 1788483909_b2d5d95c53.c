#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Interface
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

// Subject Class
typedef struct Subject {
    Observer* observers[10];
    int count;
    int value;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

// Concrete Observer
void concreteObserverUpdate(Observer* self, int newValue) {
    printf("Observer received: %d\n", newValue);
}

// Concrete Subject
void subjectAttach(Subject* self, Observer* observer) {
    if (self->count < 10) {
        self->observers[self->count++] = observer;
    }
}

void subjectDetach(Subject* self, Observer* observer) {
    for (int i = 0; i < self->count; i++) {
        if (self->observers[i] == observer) {
            self->observers[i] = self->observers[--self->count];
            break;
        }
    }
}

void subjectNotify(Subject* self) {
    for (int i = 0; i < self->count; i++) {
        self->observers[i]->update(self->observers[i], self->value);
    }
}

void subjectSetValue(Subject* self, int newValue) {
    self->value = newValue;
    subjectNotify(self);
}

int main() {
    srand(time(NULL));

    Subject subject = {0};
    Observer observer = {concreteObserverUpdate};

    subject.attach = subjectAttach;
    subject.detach = subjectDetach;
    subject.notify = subjectNotify;

    subject.attach(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subjectSetValue(&subject, rand() % 100);
        sleep(1);
    }

    subject.detach(&subject, &observer);

    return 0;
}