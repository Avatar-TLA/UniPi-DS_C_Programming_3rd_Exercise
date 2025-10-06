#ifndef PIZZA_SYSTEM_H
#define PIZZA_SYSTEM_H

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <ctype.h>
#include <windows.h>

#define MAX_USERS 200
#define MAX_STRING_LENGTH 50
#define MIN_STREET_NUM 1
#define MAX_STREET_NUM 499
#define MIN_POSTAL_CODE 10000
#define MAX_POSTAL_CODE 19999

typedef struct user {
    int ordernum, strnum, pcode, isclient, hasinfo, hasorder;
    char *username, *password, *name, *lastname, *street, *pizza, *date;
    float price;
} User;

// Global variables
extern int notif, ordernumber, userlist;
extern User *userlog[MAX_USERS];

// Function declarations
void startup();
void admin_login();
void admin_screen();
void notifications();
void pass_create(int i);
void view_orders();
void search_orders();
void client_pick();
void client_register();
void client_login();
void client_screen(int i);
void information(int i);
void order(int i);
void clear_screen();
char* safe_string_input(int max_length);
int get_string_input(char* buffer, int max_length);
void print_menu(const char* title, const char* options[], int count);
void print_header(const char* title);
int validate_postal_code(int code);
int validate_street_number(int num);

#endif