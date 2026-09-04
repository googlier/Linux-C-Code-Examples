#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    int length;
} String;

String *create_string(char *initial_data) {
    String *str = (String *)malloc(sizeof(String));
    str->data = strdup(initial_data);
    str->length = strlen(initial_data);
    return str;
}

void destroy_string(String *str) {
    free(str->data);
    free(str);
}

String *reverse_string(String *str) {
    String *result = create_string("");
    for (int i = str->length - 1; i >= 0; i--) {
        result->data = realloc(result->data, (result->length + 2) * sizeof(char));
        result->data[result->length++] = str->data[i];
        result->data[result->length] = '\0';
    }
    return result;
}

void print_string(String *str) {
    printf("%s\n", str->data);
}

int main() {
    srand(time(NULL));
    String *original = create_string("Hello, World!");
    String *reversed = reverse_string(original);
    printf("Original: ");
    print_string(original);
    printf("Reversed: ");
    print_string(reversed);
    destroy_string(original);
    destroy_string(reversed);
    return 0;
}