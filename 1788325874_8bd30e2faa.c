#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
    int observer_count;
} Subject;

void subject_attach(Subject* subject, Observer* observer) {
    subject->observers[subject->observer_count++] = observer;
}

void subject_update(Subject* subject, int value) {
    subject->value = value;
    for (int i = 0; i < subject->observer_count; i++) {
        subject->observers[i]->update(subject->value);
    }
}

void observer_update(int value) {
    printf("Value updated to: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, (Observer*)malloc(5 * sizeof(Observer)), 0};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].update = observer_update;
        subject_attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject_update(&subject, rand() % 100);
        sleep(1);
    }

    free(subject.observers);

    return 0;
}