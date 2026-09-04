#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer design pattern
struct Observer {
    struct Observer* next;
    void (*update)(int);
};

struct Subject {
    struct Observer* observers;
};

void Subject::attach(struct Observer* observer) {
    observer->next = observers;
    observers = observer;
}

void Subject::detach(struct Observer* observer) {
    struct Observer* current = observers;
    if (current == observer) {
        observers = observer->next;
    } else {
        while (current->next != observer) {
            current = current->next;
        }
        current->next = observer->next;
    }
}

void Subject::notify(int value) {
    struct Observer* observer = observers;
    while (observer != NULL) {
        observer->update(value);
        observer = observer->next;
    }
}

// Main function
int main() {
    srand(time(NULL));
    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton value: %d\n", singleton->value);

    struct Subject subject;
    subject.observers = NULL;

    struct Observer observer1 = {NULL, [](int value) { printf("Observer 1: %d\n", value); }};
    struct Observer observer2 = {NULL, [](int value) { printf("Observer 2: %d\n", value); }};

    Subject::attach(&subject, &observer1);
    Subject::attach(&subject, &observer2);

    subject.notify(singleton->value);

    Subject::detach(&subject, &observer1);

    subject.notify(singleton->value);

    return 0;
}