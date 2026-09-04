#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
struct Logger {
    static Logger* instance;
    FILE* file;

    Logger() {
        file = fopen("log.txt", "w");
    }

    ~Logger() {
        if (file) {
            fclose(file);
        }
    }

    static Logger* getInstance() {
        if (!instance) {
            instance = new Logger();
        }
        return instance;
    }

    void log(const char* message) {
        fprintf(file, "%s\n", message);
    }
};

Logger* Logger::instance = nullptr;

void generateRandomArray(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; ++i) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE];
    generateRandomArray(arr, SIZE);
    printf("Random Array: ");
    printArray(arr, SIZE);

    Logger* logger = Logger::getInstance();
    logger->log("Random Array Generated");

    return 0;
}