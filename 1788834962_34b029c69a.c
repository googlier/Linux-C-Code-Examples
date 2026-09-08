#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
#define Singleton(class_name) \
    class_name* GetInstance() { \
        static class_name instance; \
        return &instance; \
    } \
private: \
    class_name() {} \
    class_name(const class_name&) = delete; \
    class_name& operator=(const class_name&) = delete;

struct RandomArray {
    int data[ARRAY_SIZE];

    void Initialize() {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; ++i) {
            data[i] = rand() % 100;
        }
    }

    int GetMax() {
        int max = data[0];
        for (int i = 1; i < ARRAY_SIZE; ++i) {
            if (data[i] > max) {
                max = data[i];
            }
        }
        return max;
    }
} Singleton(RandomArray)

int main() {
    RandomArray::GetInstance()->Initialize();
    printf("Maximum value: %d\n", RandomArray::GetInstance()->GetMax());
    return 0;
}