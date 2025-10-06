#include "pizza_system.h"

void view_orders() {
    print_header("All Orders");
    
    if (ordernumber <= 1) {
        puts("No orders in the system.");
    } else {
        int order_count = 0;
        puts("Order List:");
        puts("--------------------------------");
        
        for (int i = 0; i < userlist; i++) {
            if (userlog[i]->hasorder == 1) {
                order_count++;
                printf("Order #%d | %s %s | %s %d, %d | %s (%.2f EUR)\n", 
                       userlog[i]->ordernum, userlog[i]->name, userlog[i]->lastname,
                       userlog[i]->street, userlog[i]->strnum, userlog[i]->pcode,
                       userlog[i]->pizza, userlog[i]->price);
            }
        }
        puts("--------------------------------");
        printf("Total orders: %d\n", order_count);
    }
    
    puts("\nPress Enter to continue...");
    getchar();
    clear_screen();
    admin_screen();
}

void search_orders() {
    print_header("Search Orders");
    
    if (ordernumber <= 1) {
        puts("No orders in the system.");
    } else {
        char search_input[10];
        printf("Enter first character of lastname: ");
        
        if (get_string_input(search_input, sizeof(search_input)) && strlen(search_input) > 0) {
            char search_char = search_input[0];
            char lower_char = (char)tolower(search_char);
            char upper_char = (char)toupper(search_char);
            int found = 0;
            
            printf("\nSearch results for '%c':\n", search_char);
            puts("--------------------------------");
            
            for (int i = 0; i < userlist; i++) {
                if (userlog[i]->hasorder == 1) {
                    if ((userlog[i]->lastname[0] == lower_char) || (userlog[i]->lastname[0] == upper_char)) {
                        found++;
                        printf("Order #%d | %s %s | %s %d, %d | %s (%.2f EUR)\n", 
                               userlog[i]->ordernum, userlog[i]->name, userlog[i]->lastname,
                               userlog[i]->street, userlog[i]->strnum, userlog[i]->pcode,
                               userlog[i]->pizza, userlog[i]->price);
                    }
                }
            }
            
            puts("--------------------------------");
            if (found == 0) {
                printf("No orders found for lastname starting with '%c'.\n", search_char);
            } else {
                printf("Found %d order(s).\n", found);
            }
        }
    }
    
    puts("\nPress Enter to continue...");
    getchar();
    clear_screen();
    admin_screen();
}