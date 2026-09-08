#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*create)(void);
} Factory;

int createObject() {
    return rand() % 100;
}

Factory factory = {createObject};

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
};

struct Subject {
    Observer* observers[10];
    int count;
    void (*addObserver)(Subject*, Observer*);
    void (*notify)(Subject*, int);
};

void add(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notify(Subject* subject, int value) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->observers[i], value);
    }
}

// Strategy Pattern
typedef struct Strategy Strategy;
typedef struct Context Context;

struct Strategy {
    void (*execute)(Strategy*, int);
};

struct Context {
    Strategy* strategy;
    void (*setStrategy)(Context*, Strategy*);
    void (*executeStrategy)(Context*, int);
};

void execute(Strategy* strategy, int value) {
    printf("Executing strategy with value: %d\n", value);
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    context->strategy->execute(context->strategy, value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0, add, notify};
    Observer observer = {NULL};
    observer.update = printf;

    Context context = {NULL, setStrategy, executeStrategy};
    Strategy strategy = {execute};

    setStrategy(&context, &strategy);
    executeStrategy(&context, 42);

    getInstance()->value = 10;
    printf("Singleton value: %d\n", getInstance()->value);

    int object = factory.create();
    printf("Factory object: %d\n", object);

    return 0;
}