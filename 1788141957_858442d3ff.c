```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void Subject_addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void Subject_removeObserver(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void Subject_notifyObservers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void Observer_update(int value) {
    printf("New value: %d\n", value);
}

int main() {
    srand(time(0));
    Subject subject = {rand() % 100, NULL};
    Observer observer1 = {Observer_update, NULL};
    Observer observer2 = {Observer_update, NULL};

    Subject_addObserver(&subject, &observer1);
    Subject_addObserver(&subject, &observer2);

    subject.value = rand() % 100;
    Subject_notifyObservers(&subject);

    Subject_removeObserver(&subject, &observer1);

    subject.value = rand() % 100;
    Subject_notifyObservers(&subject);

    return 0;
}
```