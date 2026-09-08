#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_INSTANCE(type) ((type*)SingleトンInstance::getInstance())

typedef struct {
    int value;
} Data;

class SingletonトンInstance {
private:
    static SingletonトンInstance* instance;
    Data* data;

    SingletonトンInstance() {
        data = (Data*)malloc(sizeof(Data));
        data->value = rand() % 100;
    }

public:
    static SingletonトンInstance* getInstance() {
        if (instance == NULL) {
            instance = new SingletonトンInstance();
        }
        return instance;
    }

    Data* getData() {
        return data;
    }
};

int main() {
    srand(time(NULL));

    SingletonトンInstance* instance = GET_INSTANCE(SingletonトンInstance);
    Data* data = instance->getData();

    printf("Random Value: %d\n", data->value);

    return 0;
}