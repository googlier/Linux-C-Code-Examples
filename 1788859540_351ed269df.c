#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE \
    static Singleton* _instance = NULL; \
    static pthread_mutex_t _mutex = PTHREAD_MUTEX_INITIALIZER

class Singleton {
public:
    SINGLETON_INSTANCE;

    static Singleton* getInstance() {
        if (_instance == NULL) {
            pthread_mutex_lock(&_mutex);
            if (_instance == NULL) {
                _instance = new Singleton();
            }
            pthread_mutex_unlock(&_mutex);
        }
        return _instance;
    }

    void doSomething() {
        printf("Doing something\n");
    }

private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Singleton* instance;
    if (choice == 0) {
        instance = Singleton::getInstance();
    } else {
        instance = new Singleton();
        delete instance;
    }

    instance->doSomething();

    return 0;
}