#include "pizza_system.h"

void client_pick() {
    const char* options[] = {"Register - Create new account", "Login - Access existing account"};
    char choice[MAX_STRING_LENGTH];
    
    while (1) {
        print_menu("Client Portal", options, 2);
        printf("Enter choice (1-2): ");
        
        if (get_string_input(choice, MAX_STRING_LENGTH)) {
            if (strcmp(choice, "1") == 0 || strcmp(choice, "Register") == 0) {
                clear_screen();
                client_register();
                break;
            } else if (strcmp(choice, "2") == 0 || strcmp(choice, "Login") == 0) {
                clear_screen();
                client_login();
                break;
            } else {
                puts("Invalid choice. Please try again.\n");
            }
        }
    }
}

void client_register() {
    print_header("Client Registration");
    
    userlog[userlist] = (User*)malloc(sizeof(User));
    if (userlog[userlist] == NULL) {
        puts("Memory allocation failed!");
        return;
    }
    
    userlog[userlist]->username = safe_string_input(MAX_STRING_LENGTH);
    
    printf("Choose your username: ");
    if (!get_string_input(userlog[userlist]->username, MAX_STRING_LENGTH)) {
        free(userlog[userlist]->username);
        free(userlog[userlist]);
        return;
    }
    
    // Check for duplicate usernames
    for (int i = 0; i < userlist; i++) {
        if (strcmp(userlog[userlist]->username, userlog[i]->username) == 0) {
            printf("Username '%s' already exists. Choose another: ", userlog[userlist]->username);
            if (!get_string_input(userlog[userlist]->username, MAX_STRING_LENGTH)) {
                free(userlog[userlist]->username);
                free(userlog[userlist]);
                return;
            }
            i = -1; // Restart the check
        }
    }
    
    userlog[userlist]->isclient = 0;
    userlog[userlist]->hasinfo = 0;
    userlog[userlist]->hasorder = 0;
    notif++;
    userlist++;
    
    puts("Registration submitted successfully!");
    puts("Please wait for admin approval to receive your login credentials.");
    puts("\nPress Enter to continue...");
    getchar();
    clear_screen();
    startup();
}

void client_login() {
    // Check if any clients exist
    int clients_exist = 0;
    for (int i = 0; i < userlist; i++) {
        if (userlog[i]->isclient == 1) {
            clients_exist = 1;
            break;
        }
    }
    
    if (!clients_exist) {
        puts("No approved clients yet. Please register first.");
        puts("\nPress Enter to continue...");
        getchar();
        clear_screen();
        startup();
        return;
    }
    
    char username[MAX_STRING_LENGTH];
    char password[MAX_STRING_LENGTH];
    
    print_header("Client Login");
    
    while (1) {
        printf("Username: ");
        if (!get_string_input(username, MAX_STRING_LENGTH)) continue;
        
        printf("Password: ");
        if (!get_string_input(password, MAX_STRING_LENGTH)) continue;
        
        int user_found = 0, password_correct = 0, user_index = 0;
        
        for (int i = 0; i < userlist; i++) {
            if (strcmp(username, userlog[i]->username) == 0) {
                user_found = 1;
                user_index = i;
                
                if (userlog[i]->isclient == 1) {
                    if (strcmp(password, userlog[i]->password) == 0) {
                        password_correct = 1;
                    }
                }
                break;
            }
        }
        
        if (user_found && password_correct) {
            printf("Login successful. Welcome %s!\n\n", userlog[user_index]->username);
            client_screen(user_index);
            break;
        } else if (user_found && !password_correct) {
            if (userlog[user_index]->isclient == 1) {
                char choice[MAX_STRING_LENGTH];
                puts("Invalid password!");
                printf("Try again? (y/n): ");
                if (get_string_input(choice, MAX_STRING_LENGTH)) {
                    if (choice[0] == 'n' || choice[0] == 'N') {
                        clear_screen();
                        startup();
                        break;
                    }
                }
                puts("");
            } else {
                puts("Account pending admin approval.");
                puts("Please wait for approval or contact administrator.\n");
                puts("Press Enter to return to main menu...");
                getchar();
                clear_screen();
                startup();
                break;
            }
        } else {
            char choice[MAX_STRING_LENGTH];
            puts("Username not found!");
            printf("Try again? (y/n): ");
            if (get_string_input(choice, MAX_STRING_LENGTH)) {
                if (choice[0] == 'n' || choice[0] == 'N') {
                    clear_screen();
                    startup();
                    break;
                }
            }
            puts("");
        }
    }
}