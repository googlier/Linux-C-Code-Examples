#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

void update_observer(int state) {
    printf("Observer received state: %d\n", state);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};

    Observer observer1 = {update_observer, NULL};
    Observer observer2 = {update_observer, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    return 0;
}