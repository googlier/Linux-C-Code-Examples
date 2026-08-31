#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory design pattern
typedef struct {
    int (*generate)(int);
} Generator;

int randomGenerator(int seed) {
    return rand() % seed;
}

Generator createGenerator(int seed) {
    Generator gen;
    gen.generate = randomGenerator;
    srand(seed);
    return gen;
}

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int initialValue) {
    static Singleton instance;
    instance.value = initialValue;
    return &instance;
}

// Observer design pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

void updateObserver(Observer* observer, int value) {
    observer->update(observer, value);
}

Observer* createObserver(void (*callback)(Observer*, int), Observer* next) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = callback;
    observer->next = next;
    return observer;
}

// Subject class
typedef struct {
    Observer* head;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void notify(Subject* subject, int value) {
    Observer* observer = subject->head;
    while (observer != NULL) {
        updateObserver(observer, value);
        observer = observer->next;
    }
}

int main() {
    Generator generator = createGenerator(time(NULL));
    Singleton* singleton = getInstance(0);
    Subject subject;

    subject.head = NULL;

    Observer* observer1 = createObserver((void (*)(Observer*, int))printf, NULL);
    Observer* observer2 = createObserver((void (*)(Observer*, int))printf, NULL);

    attach(&subject, observer1);
    attach(&subject, observer2);

    for (int i = 0; i < SIZE; i++) {
        int value = generator.generate(i);
        singleton->value += value;
        notify(&subject, value);
    }

    return 0;
}