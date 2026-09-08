#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generateRandomNumber)();
} RandomNumberGenerator;

RandomNumberGenerator* getInstance() {
    static RandomNumberGenerator instance;
    static int initialized = 0;

    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % MAX_NUM;
        instance.generateRandomNumber = &getInstance;
        initialized = 1;
    }

    return &instance;
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

typedef struct {
    Observer *observers;
    int count;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject *subject, int value) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(value);
    }
}

// Strategy Design Pattern
typedef struct {
    int (*generate)();
} Strategy;

typedef struct {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

int executeStrategy(Context *context) {
    return context->strategy->generate();
}

// Factory Design Pattern
typedef struct {
    int (*generate)();
} Factory;

Factory* getRandomNumberFactory() {
    return (Factory*)malloc(sizeof(Factory));
}

Factory* getUniqueNumberFactory() {
    return (Factory*)malloc(sizeof(Factory));
}

int generateRandomNumber() {
    return getInstance()->generateRandomNumber();
}

int generateUniqueNumber() {
    int value;
    do {
        value = rand() % MAX_NUM;
    } while (getInstance()->value == value);
    getInstance()->value = value;
    return value;
}

int main() {
    RandomNumberGenerator *generator = getInstance();
    printf("Random Number: %d\n", generator->generateRandomNumber());

    Subject subject;
    subject.count = 0;
    Observer observer = { .update = printf };
    addObserver(&subject, &observer);

    Context context;
    Strategy strategy = { .generate = generateRandomNumber };
    setStrategy(&context, &strategy);

    int result = executeStrategy(&context);
    printf("Strategy Result: %d\n", result);
    notifyObservers(&subject, result);

    return 0;
}