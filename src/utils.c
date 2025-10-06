#include "pizza_system.h"

void clear_screen() {
    system("cls");
}

char* safe_string_input(int max_length) {
    char *input = (char*)malloc(max_length);
    if (input == NULL) {
        puts("Memory allocation failed!");
        exit(1);
    }
    return input;
}

int get_string_input(char* buffer, int max_length) {
    if (fgets(buffer, max_length, stdin) != NULL) {
        // Remove newline if present
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') {
            buffer[len-1] = '\0';
        }
        return 1;
    }
    return 0;
}

void print_header(const char* title) {
    puts("================================");
    printf("         %s\n", title);
    puts("================================");
}

void print_menu(const char* title, const char* options[], int count) {
    print_header(title);
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, options[i]);
    }
    puts("--------------------------------");
}

int validate_postal_code(int code) {
    return (code >= MIN_POSTAL_CODE && code <= MAX_POSTAL_CODE);
}

int validate_street_number(int num) {
    return (num >= MIN_STREET_NUM && num <= MAX_STREET_NUM);
}