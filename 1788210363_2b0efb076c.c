#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];

    // Fill array with random numbers
    for(int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }

    // Use Singleton design pattern to ensure only one instance of a logger
    typedef struct {
        FILE* logFile;
        int initialized;
    } Logger;

    Logger* get_logger() {
        static Logger logger = {NULL, 0};
        if(!logger.initialized) {
            logger.logFile = fopen("log.txt", "w");
            logger.initialized = 1;
        }
        return &logger;
    }

    void log_message(const char* message) {
        Logger* logger = get_logger();
        fprintf(logger->logFile, "%s\n", message);
    }

    // Log the sum of array elements
    int sum = 0;
    for(int i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }
    log_message("Sum of array elements: ");
    log_message(buffer);

    // Log the maximum element
    int max = array[0];
    for(int i = 1; i < ARRAY_SIZE; i++) {
        if(array[i] > max) {
            max = array[i];
        }
    }
    log_message("Maximum element: ");
    log_message(buffer);

    fclose(get_logger()->logFile);
    return 0;
}