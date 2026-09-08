#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Observer Pattern
typedef struct Observer {
    int (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

int notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
    return 0;
}

int updateObserver(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
    return 0;
}

// Problem: Generate a random number and notify observers when the number is divisible by 5

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};

    addObserver(&subject, &observer);

    for (int i = 0; i < MAX_NUM; i++) {
        subject.value = rand() % 100;
        if (subject.value % 5 == 0) {
            notifyObservers(&subject);
        }
    }

    return 0;
}