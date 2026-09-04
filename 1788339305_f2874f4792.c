#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

// Observer Pattern
struct Observer {
    void (*update)(int);
};

struct Subject {
    int data;
    struct Observer *observers[MAX];
    int count;
};

void addObserver(struct Subject *subject, struct Observer *observer) {
    subject->observers[subject->count++] = observer;
}

void removeObserver(struct Subject *subject, struct Observer *observer) {
    for (int i = 0; i < subject->count; i++) {
        if (subject->observers[i] == observer) {
            subject->observers[i] = subject->observers[subject->count - 1];
            subject->count--;
            break;
        }
    }
}

void notifyObservers(struct Subject *subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->data);
    }
}

void updateObserver(int data) {
    printf("Data updated: %d\n", data);
}

int main() {
    srand(time(0));
    struct Subject subject;
    subject.count = 0;

    struct Observer observer = {updateObserver};

    addObserver(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        notifyObservers(&subject);
        sleep(1);
    }

    removeObserver(&subject, &observer);

    return 0;
}