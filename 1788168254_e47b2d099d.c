#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Observer Pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(int);
    Observer* next;
};

typedef struct Subject Subject;
struct Subject {
    Observer* observers;
    int value;
};

void Subject_addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void Subject_setValue(Subject* subject, int newValue) {
    subject->value = newValue;
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

void Observer_update(int value) {
    printf("Received update: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0};
    Observer observer1 = {Observer_update, NULL};
    Observer observer2 = {Observer_update, NULL};

    Subject_addObserver(&subject, &observer1);
    Subject_addObserver(&subject, &observer2);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Subject_setValue(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}