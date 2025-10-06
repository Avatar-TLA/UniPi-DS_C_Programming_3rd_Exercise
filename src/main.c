#include "pizza_system.h"

// Global variables definition
int notif = 0, ordernumber = 1, userlist = 0;
User *userlog[MAX_USERS];

int main() {
    puts("================================");
    puts("  Demoup Pizza Ordering System");
    puts("================================");
    puts("");
    startup();
    return 0;
}