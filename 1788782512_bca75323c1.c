#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Problem: Implement a function that returns the current date and time in a formatted string
void getCurrentDateTime(char* buffer, size_t size) {
    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", timeinfo);
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char dateTime[50];
    getCurrentDateTime(dateTime, sizeof(dateTime));
    printf("Current DateTime: %s\n", dateTime);

    return 0;
}