#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
struct Observer {
    struct Observer* next;
    void (*update)(int);
};

struct Subject {
    struct Observer* observers;
    int value;
};

void attach(struct Subject* subject, struct Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(struct Subject* subject, struct Observer* observer) {
    struct Observer* current = subject->observers;
    struct Observer* prev = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(struct Subject* subject) {
    struct Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

void updateObserver(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    struct Subject subject;
    subject.observers = NULL;

    struct Observer observer1;
    observer1.update = updateObserver;

    struct Observer observer2;
    observer2.update = updateObserver;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.value = getInstance()->data;
    notify(&subject);

    detach(&subject, &observer1);

    subject.value = getInstance()->data;
    notify(&subject);

    return 0;
}