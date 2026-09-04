#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

typedef struct {
    Observer* observers[10];
    int count;
} Subject;

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notify(Subject* subject, int newValue) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(newValue);
    }
}

void updateValue(Observer* observer, int newValue) {
    printf("New Value: %d\n", newValue);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.count = 0;

    Observer observer1 = {updateValue};
    Observer observer2 = {updateValue};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    Singleton* instance = getInstance();
    notify(&subject, instance->value);

    return 0;
}