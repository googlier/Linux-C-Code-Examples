#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance[count].instance = &instance[count];
        instance[count].data = rand() % 100;
        count++;
    }

    return instance[0].instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    int state;
    Observer* observers[10];
    int observerCount;
} Subject;

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->observerCount++] = observer;
}

void detach(Subject* subject, Observer* observer) {
    int i;
    for (i = 0; i < subject->observerCount; i++) {
        if (subject->observers[i] == observer) {
            subject->observers[i] = subject->observers[--subject->observerCount];
            break;
        }
    }
}

void notify(Subject* subject) {
    int i;
    for (i = 0; i < subject->observerCount; i++) {
        subject->observers[i]->update(subject->observers[i], subject->state);
    }
}

void update(Observer* observer, int state) {
    printf("Observer: State changed to %d\n", state);
}

int main() {
    srand(time(0));

    Subject subject;
    subject.state = 0;
    subject.observerCount = 0;

    Observer observer1;
    observer1.update = update;

    Observer observer2;
    observer2.update = update;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.state = getInstance()->data;
    notify(&subject);

    detach(&subject, &observer1);

    subject.state = getInstance()->data;
    notify(&subject);

    return 0;
}