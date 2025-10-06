#include "pizza_system.h"

void startup() {
    const char* options[] = {"Admin Login", "Client Portal"};
    char choice[MAX_STRING_LENGTH];
    
    while (1) {
        print_menu("Main Menu", options, 2);
        printf("Enter choice (1-2 or Admin/Client): ");
        
        if (get_string_input(choice, MAX_STRING_LENGTH)) {
            if (strcmp(choice, "1") == 0 || strcmp(choice, "Admin") == 0) {
                clear_screen();
                admin_login();
                break;
            } else if (strcmp(choice, "2") == 0 || strcmp(choice, "Client") == 0) {
                clear_screen();
                client_pick();
                break;
            } else {
                puts("Invalid choice. Please try again.\n");
            }
        }
    }
}