#include "pizza_system.h"

void client_screen(int i) {
    const char* options[] = {
        "Information - Update personal details",
        "Order - Place pizza order", 
        "Exit - Return to main menu"
    };
    char command[MAX_STRING_LENGTH];
    
    while (1) {
        printf("Welcome %s\n", userlog[i]->username);
        print_menu("Client Menu", options, 3);
        printf("Choose option (1-3): ");
        
        if (get_string_input(command, MAX_STRING_LENGTH)) {
            if (strcmp(command, "1") == 0 || strcmp(command, "Information") == 0) {
                clear_screen();
                information(i);
                break;
            } else if (strcmp(command, "2") == 0 || strcmp(command, "Order") == 0) {
                if (userlog[i]->hasinfo == 0) {
                    puts("Please register your personal information first!\n");
                    continue;
                } else {
                    clear_screen();
                    order(i);
                    break;
                }
            } else if (strcmp(command, "3") == 0 || strcmp(command, "Exit") == 0) {
                clear_screen();
                startup();
                break;
            } else {
                puts("Invalid option. Please try again.\n");
            }
        }
    }
}

void information(int i) {
    print_header("Personal Information");
    
    if (userlog[i]->hasinfo == 0) {
        userlog[i]->name = (char*)malloc(MAX_STRING_LENGTH);
        userlog[i]->lastname = (char*)malloc(MAX_STRING_LENGTH);
        userlog[i]->street = (char*)malloc(MAX_STRING_LENGTH);
        
        if (!userlog[i]->name || !userlog[i]->lastname || !userlog[i]->street) {
            puts("Memory allocation failed!");
            return;
        }
    }
    
    while (1) {
        printf("First name: ");
        if (!get_string_input(userlog[i]->name, MAX_STRING_LENGTH)) continue;
        
        printf("Last name: ");
        if (!get_string_input(userlog[i]->lastname, MAX_STRING_LENGTH)) continue;
        
        printf("Street address: ");
        if (!get_string_input(userlog[i]->street, MAX_STRING_LENGTH)) continue;
        
        char input[20];
        printf("Street number (1-499): ");
        while (1) {
            if (get_string_input(input, sizeof(input))) {
                userlog[i]->strnum = atoi(input);
                if (validate_street_number(userlog[i]->strnum)) {
                    break;
                } else {
                    printf("Invalid. Enter number between 1-499: ");
                }
            }
        }
        
        printf("Postal code (10000-19999): ");
        while (1) {
            if (get_string_input(input, sizeof(input))) {
                userlog[i]->pcode = atoi(input);
                if (validate_postal_code(userlog[i]->pcode)) {
                    break;
                } else {
                    printf("Invalid. Enter code between 10000-19999: ");
                }
            }
        }
        
        // Display entered information
        puts("\n--- Review Information ---");
        printf("Name: %s %s\n", userlog[i]->name, userlog[i]->lastname);
        printf("Address: %s %d\n", userlog[i]->street, userlog[i]->strnum);
        printf("Postal Code: %d\n", userlog[i]->pcode);
        
        char confirmation[10];
        printf("\nIs this information correct? (y/n): ");
        if (get_string_input(confirmation, sizeof(confirmation))) {
            if (confirmation[0] == 'y' || confirmation[0] == 'Y') {
                userlog[i]->hasinfo = 1;
                puts("Information saved successfully!");
                break;
            } else {
                puts("Please re-enter your information.\n");
            }
        }
    }
    
    puts("\nPress Enter to continue...");
    getchar();
    clear_screen();
    client_screen(i);
}