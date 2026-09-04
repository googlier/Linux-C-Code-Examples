#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
};

struct Subject {
    int data;
    struct Observer* observers;
};

void attach(struct Subject* subject, struct Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(struct Subject* subject) {
    struct Observer* observer = subject->observers;
    while (observer) {
        observer->update(observer, subject->data);
        observer = observer->next;
    }
}

void update_observer(struct Observer* observer, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(0));
    struct Subject subject = {rand() % 100, NULL};
    struct Observer observer = {update_observer, NULL};

    attach(&subject, &observer);

    subject.data = rand() % 100;
    notify(&subject);

    return 0;
}