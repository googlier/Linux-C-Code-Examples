#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
struct Observer {
    struct Observer *next;
    void (*update)(int);
};

struct Subject {
    int state;
    struct Observer *observers;
};

void Subject_attach(struct Subject *subject, struct Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void Subject_setState(struct Subject *subject, int newState) {
    subject->state = newState;
    struct Observer *observer = subject->observers;
    while (observer) {
        observer->update(newState);
        observer = observer->next;
    }
}

void Observer_update(struct Observer *observer, int newState) {
    printf("Observer updated to state: %d\n", newState);
}

int main() {
    srand(time(NULL));

    struct Subject *subject = malloc(sizeof(struct Subject));
    subject->state = 0;
    subject->observers = NULL;

    struct Observer *observer1 = malloc(sizeof(struct Observer));
    observer1->update = Observer_update;
    Subject_attach(subject, observer1);

    struct Observer *observer2 = malloc(sizeof(struct Observer));
    observer2->update = Observer_update;
    Subject_attach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        Subject_setState(subject, rand() % 100);
        sleep(1);
    }

    free(observer1);
    free(observer2);
    free(subject);

    return 0;
}