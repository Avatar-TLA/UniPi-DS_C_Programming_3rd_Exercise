#include "pizza_system.h"

void admin_login() {
  char username[MAX_STRING_LENGTH];
  char password[MAX_STRING_LENGTH];
  char choice[MAX_STRING_LENGTH];

  print_header("Admin Login");

  while (1) {
    printf("Username: ");
    if (!get_string_input(username, MAX_STRING_LENGTH))
      continue;

    printf("Password: ");
    if (!get_string_input(password, MAX_STRING_LENGTH))
      continue;

    if (strcmp(username, "admin") == 0 && strcmp(password, "pizza") == 0) {
      puts("Login successful. Welcome admin!\n");
      admin_screen();
      break;
    } else {
      puts("Invalid credentials!");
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

void admin_screen() {
  const char *options[] = {"Notifications - Manage client registrations",
                           "View Orders - View all orders",
                           "Search Orders - Search by lastname",
                           "Exit - Return to main menu"};
  char command[MAX_STRING_LENGTH];

  while (1) {
    print_menu("Admin Panel", options, 4);
    printf("Enter choice (1-4): ");

    if (get_string_input(command, MAX_STRING_LENGTH)) {
      if (strcmp(command, "1") == 0 || strcmp(command, "Notifications") == 0) {
        clear_screen();
        notifications();
        break;
      } else if (strcmp(command, "2") == 0 || strcmp(command, "View") == 0) {
        clear_screen();
        view_orders();
        break;
      } else if (strcmp(command, "3") == 0 || strcmp(command, "Search") == 0) {
        clear_screen();
        search_orders();
        break;
      } else if (strcmp(command, "4") == 0 || strcmp(command, "Exit") == 0) {
        clear_screen();
        startup();
        break;
      } else {
        puts("Invalid choice. Please try again.\n");
      }
    }
  }
}

void pass_create(int i) {
  size_t len = strlen(userlog[i]->username);
  userlog[i]->password = (char *)malloc(len + 1);
  if (userlog[i]->password == NULL) {
    puts("Memory allocation failed!");
    return;
  }

  strcpy(userlog[i]->password, userlog[i]->username);

  for (int j = 0; userlog[i]->password[j] != '\0'; j++) {
    if (j % 2 == 0) {
      userlog[i]->password[j] = (char)toupper(userlog[i]->password[j]);
    } else {
      userlog[i]->password[j] = (char)tolower(userlog[i]->password[j]);
    }
  }
}