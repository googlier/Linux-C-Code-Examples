#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define INSTANCE_NAME SingletonInstance
#define GET_INSTANCE(type) ((type*)SingletonInstance::getInstance())

class SingletonInstance {
private:
    static SingletonInstance* instance;
    SingletonInstance() {}
    ~SingletonInstance() {}

public:
    static SingletonInstance* getInstance() {
        if (instance == NULL) {
            instance = new SingletonInstance();
        }
        return instance;
    }

    int getRandomNumber() {
        return rand() % 100;
    }
};

SingletonInstance* SingletonInstance::instance = NULL;

int main() {
    srand(time(NULL));

    int randomNumber = GET_INSTANCE(SingletonInstance)->getRandomNumber();

    printf("Random Number: %d\n", randomNumber);

    return 0;
}