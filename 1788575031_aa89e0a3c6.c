#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
    int count;
    struct Subject* next;
} Subject;

Subject* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->value = 0;
    subject->observers = NULL;
    subject->count = 0;
    subject->next = NULL;
    return subject;
}

void addObserver(Subject* subject, Observer* observer) {
    observer->update = observer->update;
    subject->observers = realloc(subject->observers, (subject->count + 1) * sizeof(Observer));
    subject->observers[subject->count++] = *observer;
}

void notifyObservers(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i].update(&subject->observers[i], subject->value);
    }
}

void setValue(Subject* subject, int value) {
    subject->value = value;
    notifyObservers(subject);
}

// Concrete Observer
void printValue(Observer* observer, int value) {
    printf("Value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject* subject = createSubject();
    Observer observer1 = {.update = printValue};
    Observer observer2 = {.update = printValue};

    addObserver(subject, &observer1);
    addObserver(subject, &observer2);

    setValue(subject, rand() % 100);

    free(subject->observers);
    free(subject);

    return 0;
}