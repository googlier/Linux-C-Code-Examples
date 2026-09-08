#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int* data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(sizeof(int) * MAX_SIZE);
        instance.size = 0;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int*);
} Strategy;

void strategyA(int* data) {
    for (int i = 0; i < getInstance()->size; i++) {
        data[i] *= 2;
    }
}

void strategyB(int* data) {
    for (int i = 0; i < getInstance()->size; i++) {
        data[i] += 5;
    }
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Observer Design Pattern
typedef struct Observer Observer;

typedef struct {
    void (*update)(Observer*);
} Subject;

struct Observer {
    Subject* subject;
    void (*callback)(int*);
};

void subjectNotify(Subject* subject) {
    for (int i = 0; i < subject->observerCount; i++) {
        subject->observers[i]->callback(subject->data);
    }
}

typedef struct {
    Observer** observers;
    int observerCount;
    int* data;
} Subject;

void observerUpdate(Observer* observer) {
    printf("Data updated: ");
    for (int i = 0; i < getInstance()->size; i++) {
        printf("%d ", observer->subject->data[i]);
    }
    printf("\n");
}

void subjectRegister(Subject* subject, Observer* observer) {
    observer->subject = subject;
    subject->observers = realloc(subject->observers, sizeof(Observer*) * (subject->observerCount + 1));
    subject->observers[subject->observerCount] = observer;
    subject->observerCount++;
    subjectNotify(subject);
}

void subjectSetData(Subject* subject, int* data, int size) {
    getInstance()->data = data;
    getInstance()->size = size;
    subject->data = data;
    subjectNotify(subject);
}

int main() {
    srand(time(NULL));
    int data[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 100;
    }

    Subject subject = { .observers = NULL, .observerCount = 0, .data = data };
    Observer observer = { .callback = observerUpdate };

    subjectRegister(&subject, &observer);

    Strategy* strategy = strategies[rand() % 2];

    strategy->operation(data);

    return 0;
}