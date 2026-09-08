#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Interface
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

// Subject Interface
typedef struct Subject {
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
    int data;
} Subject;

// Concrete Subject
typedef struct ConcreteSubject {
    Subject subject;
    Observer* observers[10];
    int count;
} ConcreteSubject;

void attach(Subject* subject, Observer* observer) {
    ConcreteSubject* cs = (ConcreteSubject*)subject;
    cs->observers[cs->count++] = observer;
}

void detach(Subject* subject, Observer* observer) {
    ConcreteSubject* cs = (ConcreteSubject*)subject;
    for (int i = 0; i < cs->count; i++) {
        if (cs->observers[i] == observer) {
            for (; i < cs->count - 1; i++) {
                cs->observers[i] = cs->observers[i + 1];
            }
            cs->count--;
            break;
        }
    }
}

void notify(Subject* subject) {
    ConcreteSubject* cs = (ConcreteSubject*)subject;
    for (int i = 0; i < cs->count; i++) {
        cs->observers[i]->update(cs->observers[i], cs->data);
    }
}

// Concrete Observer
typedef struct ConcreteObserver {
    Observer observer;
    int id;
} ConcreteObserver;

void update(Observer* observer, int data) {
    ConcreteObserver* co = (ConcreteObserver*)observer;
    printf("Observer %d received data: %d\n", co->id, data);
}

int main() {
    srand(time(NULL));
    ConcreteSubject cs;
    cs.subject.attach = attach;
    cs.subject.detach = detach;
    cs.subject.notify = notify;
    cs.data = 0;
    cs.count = 0;

    ConcreteObserver co1 = {{update}, 1};
    ConcreteObserver co2 = {{update}, 2};

    cs.subject.attach(&cs.subject, &co1.observer);
    cs.subject.attach(&cs.subject, &co2.observer);

    for (int i = 0; i < 5; i++) {
        cs.data = rand() % 100;
        cs.subject.notify(&cs.subject);
        sleep(1);
    }

    cs.subject.detach(&cs.subject, &co1.observer);

    for (int i = 0; i < 5; i++) {
        cs.data = rand() % 100;
        cs.subject.notify(&cs.subject);
        sleep(1);
    }

    return 0;
}