#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE(Type, instance) \
    static Type* instance = NULL; \
    static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; \
    Type* get_instance() { \
        if (instance == NULL) { \
            pthread_mutex_lock(&mutex); \
            if (instance == NULL) { \
                instance = (Type*)malloc(sizeof(Type)); \
                if (instance == NULL) { \
                    fprintf(stderr, "Memory allocation failed\n"); \
                    exit(EXIT_FAILURE); \
                } \
                new (instance) Type(); \
            } \
            pthread_mutex_unlock(&mutex); \
        } \
        return instance; \
    }

class RandomNumberGenerator {
public:
    SINGLETON_INSTANCE(RandomNumberGenerator, instance)
    ~RandomNumberGenerator() {
        delete[] numbers;
    }
    int get_random_number() {
        if (index >= size) {
            index = 0;
        }
        return numbers[index++];
    }
private:
    RandomNumberGenerator() {
        size = 100;
        numbers = new int[size];
        srand(time(NULL));
        for (int i = 0; i < size; ++i) {
            numbers[i] = rand() % 100;
        }
        index = 0;
    }
    int* numbers;
    int size;
    int index;
};

int main() {
    RandomNumberGenerator* rng = RandomNumberGenerator::get_instance();
    for (int i = 0; i < 15; ++i) {
        printf("Random number: %d\n", rng->get_random_number());
    }
    return 0;
}