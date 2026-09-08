#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Interface
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

// Subject Interface
typedef struct Subject {
    void (*attach)(Observer *);
    void (*detach)(Observer *);
    void (*notify)(int);
    int state;
} Subject;

// Concrete Subject
typedef struct ConcreteSubject {
    Subject subject;
    int state;
} ConcreteSubject;

void ConcreteSubject_attach(Subject *s, Observer *o) {
    Observer **list = (Observer **)&((ConcreteSubject *)s)->state;
    while (*list != NULL) list = &(*list)->next;
    *list = o;
}

void ConcreteSubject_detach(Subject *s, Observer *o) {
    Observer **list = (Observer **)&((ConcreteSubject *)s)->state;
    Observer *prev = NULL;
    while (*list != NULL) {
        if (*list == o) {
            if (prev == NULL) ((ConcreteSubject *)s)->state = (int)(*list)->next;
            else prev->next = (*list)->next;
            free(o);
            break;
        }
        prev = *list;
        list = &(*list)->next;
    }
}

void ConcreteSubject_notify(Subject *s, int newState) {
    Observer *list = (Observer *)s->state;
    while (list != NULL) {
        list->update(newState);
        list = list->next;
    }
}

// Concrete Observer
typedef struct ConcreteObserver {
    Observer observer;
    int *display;
} ConcreteObserver;

void ConcreteObserver_update(Observer *o, int newState) {
    *(((ConcreteObserver *)o)->display) = newState;
    printf("Display updated: %d\n", newState);
}

int main() {
    srand(time(NULL));
    ConcreteSubject subject;
    subject.subject.attach = ConcreteSubject_attach;
    subject.subject.detach = ConcreteSubject_detach;
    subject.subject.notify = ConcreteSubject_notify;
    subject.state = NULL;

    int display1 = 0, display2 = 0;
    ConcreteObserver observer1, observer2;
    observer1.observer.update = ConcreteObserver_update;
    observer1.display = &display1;
    observer2.observer.update = ConcreteObserver_update;
    observer2.display = &display2;

    subject.subject.attach(&subject.subject, &observer1.observer);
    subject.subject.attach(&subject.subject, &observer2.observer);

    for (int i = 0; i < 5; i++) {
        int newState = rand() % 100;
        subject.state = newState;
        subject.subject.notify(&subject.subject);
        sleep(1);
    }

    subject.subject.detach(&subject.subject, &observer1.observer);
    subject.subject.detach(&subject.subject, &observer2.observer);

    return 0;
}