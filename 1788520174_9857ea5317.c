#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
};

struct Subject {
    Observer* observers[10];
    int num_observers;
    int value;
};

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->num_observers++] = observer;
}

void detach(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->num_observers; i++) {
        if (subject->observers[i] == observer) {
            subject->observers[i] = subject->observers[--subject->num_observers];
            break;
        }
    }
}

void notify(Subject* subject) {
    for (int i = 0; i < subject->num_observers; i++) {
        subject->observers[i]->update(subject->observers[i], subject->value);
    }
}

void update_observer(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

// Concrete classes
typedef struct ConcreteObserver ConcreteObserver;
typedef struct ConcreteSubject ConcreteSubject;

struct ConcreteObserver {
    Observer observer;
};

struct ConcreteSubject {
    Subject subject;
};

// Main function
int main() {
    srand(time(NULL));
    ConcreteSubject* subject = (ConcreteSubject*)malloc(sizeof(ConcreteSubject));
    ConcreteObserver* observer1 = (ConcreteObserver*)malloc(sizeof(ConcreteObserver));
    ConcreteObserver* observer2 = (ConcreteObserver*)malloc(sizeof(ConcreteObserver));

    subject->subject.num_observers = 0;
    subject->subject.value = 0;

    observer1->observer.update = update_observer;
    observer2->observer.update = update_observer;

    attach(&subject->subject, &observer1->observer);
    attach(&subject->subject, &observer2->observer);

    for (int i = 0; i < 5; i++) {
        subject->subject.value = rand() % 100;
        notify(&subject->subject);
        sleep(1);
    }

    detach(&subject->subject, &observer1->observer);
    detach(&subject->subject, &observer2->observer);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}