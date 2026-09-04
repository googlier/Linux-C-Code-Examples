#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*getValue)();
    void (*setValue)(int);
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = 0;
        singletonInstance->getValue = &getValue;
        singletonInstance->setValue = &setValue;
    }
    return singletonInstance;
}

int getValue() {
    return singletonInstance->data;
}

void setValue(int value) {
    singletonInstance->data = value;
}

// Observer Pattern
typedef struct Observer {
    int (*update)(int);
} Observer;

Observer* createObserver(int (*updateFunction)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = updateFunction;
    return observer;
}

// Subject Pattern
typedef struct {
    int value;
    Observer* observers[10];
    int count;
} Subject;

Subject* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->value = 0;
    subject->count = 0;
    return subject;
}

void attach(Subject* subject, Observer* observer) {
    if (subject->count < 10) {
        subject->observers[subject->count++] = observer;
    }
}

void detach(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->count; i++) {
        if (subject->observers[i] == observer) {
            for (int j = i; j < subject->count - 1; j++) {
                subject->observers[j] = subject->observers[j + 1];
            }
            subject->count--;
            break;
        }
    }
}

void notify(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->value);
    }
}

int update(int newValue) {
    printf("New value: %d\n", newValue);
    return newValue;
}

int main() {
    srand(time(NULL));

    Subject* subject = createSubject();
    Observer* observer1 = createObserver(update);

    attach(subject, observer1);

    subject->value = 5;
    notify(subject);

    setValue(10);

    subject->value = getValue();
    notify(subject);

    detach(subject, observer1);

    free(subject);
    free(observer1);

    return 0;
}