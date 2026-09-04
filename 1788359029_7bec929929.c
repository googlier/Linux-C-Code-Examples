#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
struct Observer {
    void (*update)(int);
};

struct Subject {
    int value;
    struct Observer *observers;
    int observer_count;
};

void Subject_registerObserver(struct Subject *subject, struct Observer *observer) {
    subject->observers[subject->observer_count++] = observer;
}

void Subject_notifyObservers(struct Subject *subject) {
    for (int i = 0; i < subject->observer_count; i++) {
        subject->observers[i]->update(subject->value);
    }
}

// Concrete Observer
void Observer_update(int value) {
    printf("Value updated: %d\n", value);
}

// Concrete Subject
struct Subject subject = {0, NULL, 0};
struct Observer observer = {Observer_update};

int main() {
    srand(time(0));
    subject.observers = (struct Observer *)malloc(10 * sizeof(struct Observer));
    Subject_registerObserver(&subject, &observer);
    
    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        Subject_notifyObservers(&subject);
        sleep(1);
    }
    
    free(subject.observers);
    return 0;
}