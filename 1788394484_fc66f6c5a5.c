#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_PATTERN(class_name) \
    static class_name* _instance = NULL; \
    static class_name* getInstance() { \
        if (_instance == NULL) { \
            _instance = new class_name(); \
        } \
        return _instance; \
    } \
    class_name(const class_name&) = delete; \
    class_name& operator=(const class_name&) = delete;

class RandomNumberGenerator {
    SINGLETON_PATTERN(RandomNumberGenerator)
private:
    RandomNumberGenerator() {}
public:
    int generateNumber(int min, int max) {
        return rand() % (max - min + 1) + min;
    }
};

int main() {
    srand(time(NULL));
    RandomNumberGenerator* rng = RandomNumberGenerator::getInstance();
    int randomNumber = rng->generateNumber(1, 100);
    printf("Random Number: %d\n", randomNumber);
    return 0;
}