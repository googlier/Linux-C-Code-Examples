#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % MAX_NUM;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int addOne(int num) {
    return num + 1;
}

int multiplyByTwo(int num) {
    return num * 2;
}

// Context Design Pattern
struct Context {
    Strategy* strategy;
    int number;
};

void Context_setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int Context_executeStrategy(Context* context) {
    return context->strategy->execute(context->number);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    struct Context context;
    context.number = singleton->value;

    Strategy strategy1 = {addOne};
    Strategy strategy2 = {multiplyByTwo};

    Context_setStrategy(&context, &strategy1);
    printf("Result using addOne strategy: %d\n", Context_executeStrategy(&context));

    Context_setStrategy(&context, &strategy2);
    printf("Result using multiplyByTwo strategy: %d\n", Context_executeStrategy(&context));

    return 0;
}