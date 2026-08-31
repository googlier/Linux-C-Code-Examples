```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern

typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify_observers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void update_value(Subject *subject, int value) {
    subject->value = value;
    notify_observers(subject);
}

void observer_update(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].update = observer_update;
        add_observer(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        update_value(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}
```