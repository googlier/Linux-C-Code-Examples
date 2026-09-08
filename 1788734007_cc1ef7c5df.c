#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
struct Observer {
    void (*update)(void*);
    struct Observer* next;
};

struct Subject {
    int value;
    struct Observer* observers;
};

void addObserver(struct Subject* subject, struct Observer* observer) {
    if (!subject->observers) {
        subject->observers = observer;
    } else {
        struct Observer* current = subject->observers;
        while (current->next) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notifyObservers(struct Subject* subject) {
    struct Observer* current = subject->observers;
    while (current) {
        current->update(subject);
        current = current->next;
    }
}

void updateValue(void* data) {
    struct Subject* subject = (struct Subject*)data;
    printf("Value updated: %d\n", subject->value);
}

// Problem: Implement a simple counter that notifies observers when its value changes

int main() {
    srand(time(NULL));

    struct Subject counter;
    counter.value = 0;
    counter.observers = NULL;

    struct Observer observer1 = {updateValue, NULL};
    struct Observer observer2 = {updateValue, NULL};

    addObserver(&counter, &observer1);
    addObserver(&counter, &observer2);

    for (int i = 0; i < 5; i++) {
        counter.value += rand() % 10;
        notifyObservers(&counter);
        sleep(1);
    }

    return 0;
}