#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON(class_name) \
    static class_name* instance = NULL; \
    static class_name* getInstance() { \
        if (instance == NULL) { \
            instance = new class_name(); \
        } \
        return instance; \
    } \
    class_name(class_name const&) = delete; \
    void operator=(class_name const&) = delete;

class DataProcessor {
public:
    SINGLETON(DataProcessor)
    void process(int data) {
        printf("Processing data: %d\n", data);
    }
};

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    DataProcessor::getInstance()->process(data);

    return 0;
}