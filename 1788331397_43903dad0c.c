#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i].update(subject->value);
    }
}

void updateObserver(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL, 0};
    Observer observer = {updateObserver};

    subject.observers = (Observer*)malloc(sizeof(Observer) * 5);

    for (int i = 0; i < 5; i++) {
        addObserver(&subject, &observer);
    }

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        notifyObservers(&subject);
    }

    free(subject.observers);

    return 0;
}