#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers[10];
    int count;
    void (*attach)(struct Subject*, struct Observer*);
    void (*detach)(struct Subject*, struct Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void detach(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->count; i++) {
        if (subject->observers[i] == observer) {
            subject->observers[i] = subject->observers[--subject->count];
            break;
        }
    }
}

void notify(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->observers[i]);
    }
}

void update(Observer* observer) {
    printf("Observer updated with value: %d\n", observer->value);
}

// Concrete Observer
typedef struct ConcreteObserver {
    Observer base;
    int value;
} ConcreteObserver;

void concreteObserverUpdate(Observer* observer) {
    ConcreteObserver* co = (ConcreteObserver*)observer;
    co->value = ((Subject*)observer)->value;
    update(observer);
}

// Concrete Subject
typedef struct ConcreteSubject {
    Subject base;
    int value;
} ConcreteSubject;

void set_value(Subject* subject, int value) {
    ConcreteSubject* cs = (ConcreteSubject*)subject;
    cs->value = value;
    notify(subject);
}

int main() {
    srand(time(NULL));

    ConcreteSubject subject = {0};
    ConcreteObserver observer1 = {0};
    ConcreteObserver observer2 = {0};

    observer1.base.update = concreteObserverUpdate;
    observer2.base.update = concreteObserverUpdate;

    attach(&subject.base, &observer1.base);
    attach(&subject.base, &observer2.base);

    for (int i = 0; i < 5; i++) {
        int value = rand() % 100;
        set_value(&subject, value);
        sleep(1);
    }

    detach(&subject.base, &observer1.base);
    detach(&subject.base, &observer2.base);

    return 0;
}