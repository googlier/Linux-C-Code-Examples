#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
    int (*process)(char*);
} Processor;

int toUpperCase(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
    return 0;
}

int toLowerCase(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
    return 0;
}

Processor* createProcessor(char* type) {
    Processor* p = (Processor*)malloc(sizeof(Processor));
    if (strcmp(type, "uppercase") == 0) {
        p->process = toUpperCase;
    } else if (strcmp(type, "lowercase") == 0) {
        p->process = toLowerCase;
    } else {
        free(p);
        return NULL;
    }
    return p;
}

void processString(Processor* p, char* input) {
    p->process(input);
}

void destroyProcessor(Processor* p) {
    free(p);
}

int main() {
    char input[MAX_LEN];
    printf("Enter a string: ");
    fgets(input, MAX_LEN, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    char type[MAX_LEN];
    printf("Enter the processor type (uppercase/lowercase): ");
    fgets(type, MAX_LEN, stdin);
    type[strcspn(type, "\n")] = 0; // Remove newline character

    Processor* processor = createProcessor(type);
    if (processor == NULL) {
        printf("Invalid processor type\n");
        return 1;
    }

    processString(processor, input);
    printf("Processed string: %s\n", input);

    destroyProcessor(processor);
    return 0;
}