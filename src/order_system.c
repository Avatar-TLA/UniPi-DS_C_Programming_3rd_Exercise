#include "pizza_system.h"

typedef struct {
    char name[20];
    float price;
    char code;
} Pizza;

static Pizza pizzas[] = {
    {"Margarita", 5.0, 'M'},
    {"Special", 8.50, 'S'},
    {"Barbecue", 7.50, 'B'}
};

void order(int i) {
    const char* menu_options[] = {
        "Margarita - 5.00 EUR",
        "Special - 8.50 EUR", 
        "Barbecue - 7.50 EUR"
    };
    
    print_menu("Pizza Menu", menu_options, 3);
    
    char input[10];
    int choice_num = 0;
    
    printf("Select pizza (1-3): ");
    while (1) {
        if (get_string_input(input, sizeof(input))) {
            choice_num = atoi(input);
            if (choice_num >= 1 && choice_num <= 3) {
                break;
            } else {
                printf("Invalid selection. Choose 1, 2, or 3: ");
            }
        }
    }
    
    Pizza selected_pizza = pizzas[choice_num - 1];
    
    printf("\nSelected: %s pizza - %.2f EUR\n", selected_pizza.name, selected_pizza.price);
    
    char confirmation[10];
    printf("Confirm order? (y/n): ");
    if (get_string_input(confirmation, sizeof(confirmation))) {
        if (confirmation[0] == 'y' || confirmation[0] == 'Y') {
            if (userlog[i]->hasorder == 0) {
                userlog[i]->pizza = (char*)malloc(20);
                if (!userlog[i]->pizza) {
                    puts("Memory allocation failed!");
                    return;
                }
            }
            
            strcpy(userlog[i]->pizza, selected_pizza.name);
            userlog[i]->ordernum = ordernumber;
            userlog[i]->price = selected_pizza.price;
            userlog[i]->hasorder = 1;
            userlog[i]->date = (char*)malloc(30);
            
            if (userlog[i]->date) {
                time_t rawtime = time(NULL);
                struct tm *ordertime = localtime(&rawtime);
                strcpy(userlog[i]->date, asctime(ordertime));
            }
            
            ordernumber++;
            
            printf("Order #%d placed successfully!\n", userlog[i]->ordernum);
            puts("Estimated delivery: 30-45 minutes");
        } else {
            puts("Order cancelled.");
        }
    }
    
    puts("\nPress Enter to continue...");
    getchar();
    clear_screen();
    client_screen(i);
}