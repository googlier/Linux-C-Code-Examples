#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(classname, ...) \
    classclass(classname, __VA_ARGS__) \
    static classname *instance = NULL; \
    static classname* getInstance() { \
        if(instance == NULL) { \
            instance = new classname(__VA_ARGS__); \
        } \
        return instance; \
    }

classclass(Counter, int count)
    SingletonClass(Counter, int)

    Counter(int initial_count) : count(initial_count) {}

    int getCount() {
        return count;
    }

    void increment() {
        count++;
    }

    void decrement() {
        count--;
    }
endclass

int main() {
    srand(time(NULL));
    int initialCount = rand() % 100;

    Counter *counter = Counter::getInstance(initialCount);
    printf("Initial count: %d\n", counter->getCount());

    counter->increment();
    printf("Count after increment: %d\n", counter->getCount());

    counter->decrement();
    printf("Count after decrement: %d\n", counter->getCount());

    return 0;
}