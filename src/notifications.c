#include "pizza_system.h"

void notifications() {
  puts("================================");
  puts("Client Registration Notifications");
  puts("================================");

  if (notif == 0) {
    puts("No pending registrations.");
  } else {
    printf("Pending registrations: %d\n\n", notif);
    int pending_users[notif], counter = 0;

    for (int i = 0; i < userlist; i++) {
      if (userlog[i]->isclient == 0) {
        pending_users[counter] = i;
        counter++;
        printf("%d. %s\n", counter, userlog[i]->username);
      }
    }

    if (counter > 0) {
      char input[10];
      int choice;

      printf("\nOptions:\n");
      printf("0. Approve ALL pending registrations\n");
      printf("1-%d. Approve specific client\n", counter);
      printf("\nEnter your choice: ");

      if (get_string_input(input, sizeof(input))) {
        choice = atoi(input);

        if (choice == 0) {
          // Approve all pending registrations
          printf("\nApproving all %d pending registrations...\n\n", counter);
          for (int j = 0; j < counter; j++) {
            int index = pending_users[j];
            userlog[index]->isclient = 1;
            pass_create(index);
            printf("Client '%s' approved - Password: %s\n",
                   userlog[index]->username, userlog[index]->password);
          }
          notif = 0; // Reset notification counter
          printf("\nAll registrations approved successfully!\n");
        } else {
          // Approve single user
          while (choice < 1 || choice > counter) {
            printf(
                "Invalid choice. Enter number (0 for all, 1-%d for specific): ",
                counter);
            if (get_string_input(input, sizeof(input))) {
              choice = atoi(input);
            }
            if (choice == 0)
              break; // Allow switching to approve all
          }

          if (choice == 0) {
            // User switched to approve all
            printf("\nApproving all %d pending registrations...\n\n", counter);
            for (int j = 0; j < counter; j++) {
              int index = pending_users[j];
              userlog[index]->isclient = 1;
              pass_create(index);
              printf("✓ Client '%s' approved - Password: %s\n",
                     userlog[index]->username, userlog[index]->password);
            }
            notif = 0;
            printf("\nAll registrations approved successfully!\n");
          } else {
            // Approve single user
            int index = pending_users[choice - 1];
            userlog[index]->isclient = 1;
            notif--;
            pass_create(index);
            printf("✓ Client '%s' approved successfully.\n",
                   userlog[index]->username);
            printf("Generated password: %s\n", userlog[index]->password);
          }
        }
      }
    }
  }

  puts("\nPress Enter to continue...");
  getchar();
  clear_screen();
  admin_screen();
}