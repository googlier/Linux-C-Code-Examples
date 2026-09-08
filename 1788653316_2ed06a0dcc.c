#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Observer Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

int notify(Subject *subject) {
    Observer *current = subject->observers;
    while (current) {
        current->update(subject->value);
        current = current->next;
    }
    return 0;
}

int add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
    return 0;
}

int update_value(Subject *subject, int new_value) {
    subject->value = new_value;
    notify(subject);
    return 0;
}

int observer_update(int new_value) {
    printf("Observer updated with value: %d\n", new_value);
    return 0;
}

int main() {
    srand(time(0));
    Subject subject = {0, NULL};

    Observer observer1 = {observer_update, NULL};
    Observer observer2 = {observer_update, NULL};

    add_observer(&subject, &observer1);
    add_observer(&subject, &observer2);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        update_value(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}