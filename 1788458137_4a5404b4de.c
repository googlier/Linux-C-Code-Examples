#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static FILE* file_instance = NULL;

FILE* get_file_instance() {
    if (file_instance == NULL) {
        file_instance = fopen("log.txt", "w");
    }
    return file_instance;
}

void log_message(const char* message) {
    FILE* file = get_file_instance();
    if (file != NULL) {
        fprintf(file, "%s\n", message);
        fclose(file);
    }
}

int main() {
    srand(time(NULL));

    int random_number = rand() % 100;
    log_message("Random Number Generated: ");
    log_message((char*)(&random_number));

    return 0;
}