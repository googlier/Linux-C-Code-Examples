#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
};

struct Subject {
    Observer* observers[10];
    int num_observers;
    int data;
};

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->num_observers++] = observer;
}

void notify(Subject* subject) {
    for (int i = 0; i < subject->num_observers; i++) {
        subject->observers[i]->update(subject->observers[i], subject->data);
    }
}

void update_observer(Observer* observer, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject subject;
    Observer observer;
    observer.update = update_observer;
    subject.num_observers = 0;

    attach(&subject, &observer);

    subject.data = rand() % 100;
    notify(&subject);

    return 0;
}