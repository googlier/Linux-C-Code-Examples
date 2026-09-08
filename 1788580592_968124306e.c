#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern

// Subject Interface
typedef struct Subject {
    void (*attach)(struct Subject *, void (*observer)(int));
    void (*detach)(struct Subject *, void (*observer)(int));
    void (*notify)(struct Subject *, int);
} Subject;

// Concrete Subject
typedef struct ConcreteSubject {
    Subject subject;
    int state;
} ConcreteSubject;

// Observer Interface
typedef void (*Observer)(int);

// Concrete Observers
void Observer1(int value) {
    printf("Observer 1: %d\n", value);
}

void Observer2(int value) {
    printf("Observer 2: %d\n");
}

// Subject Methods
void subject_attach(Subject *s, Observer observer) {
    ((ConcreteSubject *)s)->subject.attach = observer;
}

void subject_detach(Subject *s, Observer observer) {
    ((ConcreteSubject *)s)->subject.detach = observer;
}

void subject_notify(Subject *s, int value) {
    ((ConcreteSubject *)s)->subject.notify = (void (*)(Subject *, int))observer;
}

// ConcreteSubject Methods
ConcreteSubject* create_concrete_subject() {
    ConcreteSubject *cs = (ConcreteSubject *)malloc(sizeof(ConcreteSubject));
    cs->state = 0;
    cs->subject.attach = subject_attach;
    cs->subject.detach = subject_detach;
    cs->subject.notify = subject_notify;
    return cs;
}

// Main Function
int main() {
    srand(time(NULL));

    ConcreteSubject *subject = create_concrete_subject();

    Observer observer1 = Observer1;
    Observer observer2 = Observer2;

    subject->subject.attach(&subject->subject, observer1);
    subject->subject.attach(&subject->subject, observer2);

    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100;
        subject->subject.notify(&subject->subject, subject->state);
        sleep(1);
    }

    subject->subject.detach(&subject->subject, observer1);
    subject->subject.detach(&subject->subject, observer2);

    free(subject);

    return 0;
}