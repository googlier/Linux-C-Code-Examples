#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Logger {
    static struct Logger* instance;
    char buffer[100];
    struct Logger() {
        sprintf(buffer, "Logger instance created at %d\n", time(NULL));
    }
    static struct Logger* getInstance() {
        if (!instance) {
            instance = new Logger();
        }
        return instance;
    }
};

struct Logger* Logger::instance = NULL;

void logMessage(const char* message) {
    struct Logger* logger = Logger::getInstance();
    sprintf(logger->buffer, "%s %s", logger->buffer, message);
    printf("%s\n", logger->buffer);
}

// Strategy Design Pattern
typedef void (*SortStrategy)(int*, int);
void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pi = rand() % (high - low + 1) + low;
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;
        pi = low;
        for (int j = low; j < high; j++) {
            if (arr[j] < arr[high]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                i++;
            }
        }
        temp = arr[i];
        arr[i] = arr[high];
        arr[high] = temp;
        quickSort(arr, low, i-1);
        quickSort(arr, i+1, high);
    }
}

void sortArray(int* arr, int n, SortStrategy strategy) {
    strategy(arr, n);
}

int main() {
    srand(time(NULL));
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr)/sizeof(arr[0]);

    logMessage("Starting sorting...");
    sortArray(arr, n, bubbleSort);
    logMessage("Bubble sort completed.");
    sortArray(arr, n, quickSort);
    logMessage("Quick sort completed.");

    return 0;
}