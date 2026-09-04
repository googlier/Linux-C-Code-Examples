#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int state;
    Observer* observers;
};

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->state);
        observer = observer->next;
    }
}

void updateObserver(Observer* observer, int state) {
    printf("Observer updated with state: %d\n", state);
}

// Problem: Implement a simple producer-consumer problem using the Observer Pattern

void producer(Subject* subject) {
    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100;
        printf("Produced: %d\n", subject->state);
        notify(subject);
        sleep(rand() % 2);
    }
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};

    attach(&subject, &observer);

    producer(&subject);

    return 0;
}