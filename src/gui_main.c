/*
 * Pizza Ordering System - GUI Version
 * 
 * A Windows GUI application for pizza ordering with admin management.
 * Built using Win32 API for native Windows experience.
 * 
 * Features:
 * - Admin panel for order management and user approval
 * - Client registration and login system
 * - Pizza ordering with three types
 * - Order tracking and history
 */

#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

// Application constants
#define MAX_USERS 200
#define MAX_STRING_LENGTH 50
#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 500
#define BUTTON_WIDTH 180
#define BUTTON_HEIGHT 45

typedef struct user {
  int ordernum, strnum, pcode, isclient, hasinfo, hasorder;
  char *username, *password, *name, *lastname, *street, *pizza, *date;
  float price;
} User;

int notif = 0, ordernumber = 1, userlist = 0;
User *userlog[MAX_USERS];

void pass_create(int i) {
  size_t len = strlen(userlog[i]->username);
  userlog[i]->password = (char *)malloc(len + 1);
  if (userlog[i]->password == NULL)
    return;

  strcpy(userlog[i]->password, userlog[i]->username);
  for (int j = 0; userlog[i]->password[j] != '\0'; j++) {
    if (j % 2 == 0) {
      userlog[i]->password[j] = (char)toupper(userlog[i]->password[j]);
    } else {
      userlog[i]->password[j] = (char)tolower(userlog[i]->password[j]);
    }
  }
}

HWND hwndMain;
HWND hwndUsername, hwndPassword, hwndOutput;
HWND hwndFirstName, hwndLastName, hwndStreet, hwndStreetNum, hwndPostalCode;
HWND hwndSearchInput;
HWND hwndBtn1, hwndBtn2, hwndBtn3, hwndBtn4, hwndBtn5;
HWND hwndLabel1, hwndLabel2, hwndLabel3, hwndLabel4, hwndLabel5;

enum AppState {
  STATE_MAIN_MENU,
  STATE_ADMIN_LOGIN,
  STATE_ADMIN_PANEL,
  STATE_CLIENT_CHOICE,
  STATE_CLIENT_REGISTER,
  STATE_CLIENT_LOGIN,
  STATE_CLIENT_PANEL,
  STATE_ORDER_PIZZA,
  STATE_VIEW_ORDERS,
  STATE_NOTIFICATIONS,
  STATE_EDIT_INFO,
  STATE_SEARCH_ORDERS
};

enum AppState currentState = STATE_MAIN_MENU;
int currentUserIndex = -1;

#define ID_USERNAME 101
#define ID_PASSWORD 102
#define ID_FIRSTNAME 103
#define ID_LASTNAME 104
#define ID_STREET 105
#define ID_STREETNUM 106
#define ID_POSTALCODE 107
#define ID_SEARCH_INPUT 108
#define ID_BTN1 201
#define ID_BTN2 202
#define ID_BTN3 203
#define ID_BTN4 204
#define ID_BTN5 205
#define ID_OUTPUT 301
#define ID_CHECKBOX_BASE 400

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK EditSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                                  LPARAM lParam);
void ShowMainMenu(), ShowAdminLogin(), ShowAdminPanel(), ShowClientChoice();
void ShowClientRegister(), ShowClientLogin(), ShowClientPanel(),
    ShowOrderPizza();
void ShowViewOrders(), ShowNotifications(), ShowEditInfo(), ShowSearchOrders(),
    ClearControls();

WNDPROC originalEditProc = NULL;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow) {
  (void)hPrevInstance;
  (void)lpCmdLine;

  WNDCLASS wc = {0};
  wc.lpfnWndProc = WindowProc;
  wc.hInstance = hInstance;
  wc.lpszClassName = "PizzaSystemWindow";
  wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
  wc.hCursor = LoadCursor(NULL, IDC_ARROW);
  RegisterClass(&wc);

  hwndMain =
      CreateWindowEx(0, "PizzaSystemWindow", "Demoup Pizza Ordering System",
                     WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 600,
                     500, NULL, NULL, hInstance, NULL);

  if (hwndMain == NULL)
    return 0;

  ShowWindow(hwndMain, nCmdShow);
  ShowMainMenu();

  MSG msg = {0};
  while (GetMessage(&msg, NULL, 0, 0)) {
    // Handle Enter key before IsDialogMessage processes it
    if (msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN) {
      HWND focused = GetFocus();
      if (focused == hwndUsername || focused == hwndPassword) {
        // Trigger the login/register button
        SendMessage(hwndMain, WM_COMMAND, MAKEWPARAM(ID_BTN1, BN_CLICKED),
                    (LPARAM)hwndBtn1);
        continue;
      }
    }

    // Handle Tab navigation and other dialog-like behavior
    if (!IsDialogMessage(hwndMain, &msg)) {
      TranslateMessage(&msg);
      DispatchMessage(&msg);
    }
  }
  return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                            LPARAM lParam) {
  if (uMsg == WM_DESTROY) {
    PostQuitMessage(0);
    return 0;
  }

  if (uMsg == WM_COMMAND && HIWORD(wParam) == BN_CLICKED) {
    int id = LOWORD(wParam);
    char username[MAX_STRING_LENGTH], password[MAX_STRING_LENGTH];

    switch (currentState) {
    case STATE_MAIN_MENU:
      if (id == ID_BTN1)
        ShowAdminLogin();
      else if (id == ID_BTN2)
        ShowClientChoice();
      break;

    case STATE_ADMIN_LOGIN:
      if (id == ID_BTN1) {
        GetWindowText(hwndUsername, username, MAX_STRING_LENGTH);
        GetWindowText(hwndPassword, password, MAX_STRING_LENGTH);
        if (strcmp(username, "admin") == 0 && strcmp(password, "pizza") == 0) {
          ShowAdminPanel();
        } else {
          MessageBox(hwndMain, "Invalid credentials.", "Login Failed",
                     MB_OK | MB_ICONERROR);
        }
      } else if (id == ID_BTN2)
        ShowMainMenu();
      break;

    case STATE_ADMIN_PANEL:
      if (id == ID_BTN1)
        ShowNotifications();
      else if (id == ID_BTN2)
        ShowViewOrders();
      else if (id == ID_BTN3)
        ShowSearchOrders();
      else if (id == ID_BTN4)
        ShowMainMenu();
      break;

    case STATE_CLIENT_CHOICE:
      if (id == ID_BTN1)
        ShowClientRegister();
      else if (id == ID_BTN2)
        ShowClientLogin();
      else if (id == ID_BTN3)
        ShowMainMenu();
      break;

    case STATE_CLIENT_REGISTER:
      if (id == ID_BTN1) {
        GetWindowText(hwndUsername, username, MAX_STRING_LENGTH);
        if (strlen(username) == 0) {
          MessageBox(hwndMain, "Please enter a username.", "Error",
                     MB_OK | MB_ICONERROR);
          break;
        }
        int exists = 0;
        for (int i = 0; i < userlist; i++) {
          if (strcmp(userlog[i]->username, username) == 0) {
            exists = 1;
            break;
          }
        }
        if (exists) {
          MessageBox(hwndMain, "Username already exists!", "Error",
                     MB_OK | MB_ICONERROR);
        } else if (userlist < MAX_USERS) {
          userlog[userlist] = (User *)malloc(sizeof(User));
          userlog[userlist]->username = (char *)malloc(strlen(username) + 1);
          strcpy(userlog[userlist]->username, username);
          userlog[userlist]->isclient = 0;  // 0 = pending approval, 1 = approved
          userlog[userlist]->hasinfo = 0;
          userlog[userlist]->hasorder = 0;
          userlog[userlist]->password = NULL;
          notif++;
          userlist++;
          MessageBox(hwndMain, "Registration sent!\nWait for admin approval.",
                     "Success", MB_OK | MB_ICONINFORMATION);
          ShowClientChoice();
        }
      } else if (id == ID_BTN2)
        ShowClientChoice();
      break;

    case STATE_CLIENT_LOGIN:
      if (id == ID_BTN1) {
        GetWindowText(hwndUsername, username, MAX_STRING_LENGTH);
        GetWindowText(hwndPassword, password, MAX_STRING_LENGTH);
        int found = -1;
        for (int i = 0; i < userlist; i++) {
          if (userlog[i]->isclient &&
              strcmp(userlog[i]->username, username) == 0) {
            if (userlog[i]->password &&
                strcmp(userlog[i]->password, password) == 0) {
              found = i;
              break;
            }
          }
        }
        if (found >= 0) {
          currentUserIndex = found;
          ShowClientPanel();
        } else {
          MessageBox(hwndMain, "Invalid credentials or not approved yet.",
                     "Login Failed", MB_OK | MB_ICONERROR);
        }
      } else if (id == ID_BTN2)
        ShowClientChoice();
      break;

    case STATE_CLIENT_PANEL:
      if (id == ID_BTN1) {
        ShowEditInfo();
      } else if (id == ID_BTN2) {
        if (userlog[currentUserIndex]->hasinfo == 0) {
          MessageBox(hwndMain,
                     "Please register your personal information first!",
                     "Information Required", MB_OK | MB_ICONWARNING);
        } else {
          ShowOrderPizza();
        }
      } else if (id == ID_BTN3) {
        char orders[1000] = "Your Orders:\n\n";
        if (userlog[currentUserIndex]->hasorder) {
          char temp[300];
          sprintf(temp,
                  "Order #%d\nPizza: %s (%.2f EUR)\nDelivery Address: %s %d, "
                  "%d\nDate: %s",
                  userlog[currentUserIndex]->ordernum,
                  userlog[currentUserIndex]->pizza,
                  userlog[currentUserIndex]->price,
                  userlog[currentUserIndex]->street,
                  userlog[currentUserIndex]->strnum,
                  userlog[currentUserIndex]->pcode,
                  userlog[currentUserIndex]->date);
          strcat(orders, temp);
        } else {
          strcat(orders, "No orders yet.");
        }
        MessageBox(hwndMain, orders, "My Orders", MB_OK | MB_ICONINFORMATION);
      } else if (id == ID_BTN4)
        ShowMainMenu();
      break;

    case STATE_ORDER_PIZZA:
      if (id >= ID_BTN1 && id <= ID_BTN3) {
        const char *pizzas[] = {"Margarita", "Special", "Barbecue"};
        float prices[] = {5.00, 8.50, 7.50};
        int choice = id - ID_BTN1;

        userlog[currentUserIndex]->pizza =
            (char *)malloc(strlen(pizzas[choice]) + 1);
        strcpy(userlog[currentUserIndex]->pizza, pizzas[choice]);
        userlog[currentUserIndex]->price = prices[choice];
        userlog[currentUserIndex]->ordernum = ordernumber++;

        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        userlog[currentUserIndex]->date = (char *)malloc(20);
        strftime(userlog[currentUserIndex]->date, 20, "%Y-%m-%d", tm_info);
        userlog[currentUserIndex]->hasorder = 1;

        char msg[200];
        sprintf(msg,
                "Order confirmed!\n\nPizza: %s\nPrice: %.2f EUR\nOrder #%d",
                pizzas[choice], prices[choice],
                userlog[currentUserIndex]->ordernum);
        MessageBox(hwndMain, msg, "Order Confirmed",
                   MB_OK | MB_ICONINFORMATION);
        ShowClientPanel();
      } else if (id == ID_BTN4)
        ShowClientPanel();
      break;

    case STATE_NOTIFICATIONS:
      if (id == ID_BTN1) { // Approve Selected
        char output[2000] = "Approved Registrations:\n\n";
        int approved = 0;
        
        for (int i = 0; i < userlist; i++) {
          if (userlog[i]->isclient == 0) { // Pending user
            HWND checkbox = GetDlgItem(hwndMain, ID_CHECKBOX_BASE + i);
            if (checkbox && SendMessage(checkbox, BM_GETCHECK, 0, 0) == BST_CHECKED) {
              userlog[i]->isclient = 1;
              pass_create(i);
              char temp[150];
              sprintf(temp, "User: %s\nPassword: %s\n\n", userlog[i]->username,
                      userlog[i]->password);
              strcat(output, temp);
              approved++;
              notif--;
            }
          }
        }
        
        if (approved > 0) {
          MessageBox(hwndMain, output, "Approved Registrations",
                     MB_OK | MB_ICONINFORMATION);
          ShowNotifications(); // Refresh the view
        } else {
          MessageBox(hwndMain, "No users selected for approval.", "Notifications",
                     MB_OK | MB_ICONWARNING);
        }
      } else if (id == ID_BTN2) { // Back
        ShowAdminPanel();
      } else if (id == ID_BTN3) { // Select All
        for (int i = 0; i < userlist; i++) {
          if (userlog[i]->isclient == 0) { // Pending user
            HWND checkbox = GetDlgItem(hwndMain, ID_CHECKBOX_BASE + i);
            if (checkbox) {
              SendMessage(checkbox, BM_SETCHECK, BST_CHECKED, 0);
            }
          }
        }
      } else if (id == ID_BTN4) { // Approve All
        char output[2000] = "Approved Registrations:\n\n";
        int approved = 0;
        
        for (int i = 0; i < userlist; i++) {
          if (userlog[i]->isclient == 0) { // Pending user
            userlog[i]->isclient = 1;
            pass_create(i);
            char temp[150];
            sprintf(temp, "User: %s\nPassword: %s\n\n", userlog[i]->username,
                    userlog[i]->password);
            strcat(output, temp);
            approved++;
          }
        }
        
        if (approved > 0) {
          notif = 0;
          MessageBox(hwndMain, output, "Approved Registrations",
                     MB_OK | MB_ICONINFORMATION);
          ShowAdminPanel();
        } else {
          MessageBox(hwndMain, "No pending registrations.", "Notifications",
                     MB_OK | MB_ICONINFORMATION);
        }
      }
      break;

    case STATE_VIEW_ORDERS:
      if (id == ID_BTN1)
        ShowAdminPanel();
      break;

    case STATE_EDIT_INFO:
      if (id == ID_BTN1) {
        // Save information
        char firstName[MAX_STRING_LENGTH], lastName[MAX_STRING_LENGTH];
        char street[MAX_STRING_LENGTH], streetNum[20], postalCode[20];

        GetWindowText(hwndFirstName, firstName, MAX_STRING_LENGTH);
        GetWindowText(hwndLastName, lastName, MAX_STRING_LENGTH);
        GetWindowText(hwndStreet, street, MAX_STRING_LENGTH);
        GetWindowText(hwndStreetNum, streetNum, sizeof(streetNum));
        GetWindowText(hwndPostalCode, postalCode, sizeof(postalCode));

        if (strlen(firstName) == 0 || strlen(lastName) == 0 ||
            strlen(street) == 0 || strlen(streetNum) == 0 ||
            strlen(postalCode) == 0) {
          MessageBox(hwndMain, "Please fill in all fields.", "Error",
                     MB_OK | MB_ICONERROR);
          break;
        }

        int streetNumInt = atoi(streetNum);
        int postalCodeInt = atoi(postalCode);

        if (streetNumInt < 1 || streetNumInt > 499) {
          MessageBox(hwndMain, "Street number must be between 1 and 499.",
                     "Error", MB_OK | MB_ICONERROR);
          break;
        }

        if (postalCodeInt < 10000 || postalCodeInt > 19999) {
          MessageBox(hwndMain, "Postal code must be between 10000 and 19999.",
                     "Error", MB_OK | MB_ICONERROR);
          break;
        }

        // Allocate memory if needed
        if (userlog[currentUserIndex]->hasinfo == 0) {
          userlog[currentUserIndex]->name = (char *)malloc(MAX_STRING_LENGTH);
          userlog[currentUserIndex]->lastname =
              (char *)malloc(MAX_STRING_LENGTH);
          userlog[currentUserIndex]->street = (char *)malloc(MAX_STRING_LENGTH);
        }

        strcpy(userlog[currentUserIndex]->name, firstName);
        strcpy(userlog[currentUserIndex]->lastname, lastName);
        strcpy(userlog[currentUserIndex]->street, street);
        userlog[currentUserIndex]->strnum = streetNumInt;
        userlog[currentUserIndex]->pcode = postalCodeInt;
        userlog[currentUserIndex]->hasinfo = 1;

        MessageBox(hwndMain, "Information saved successfully!", "Success",
                   MB_OK | MB_ICONINFORMATION);
        ShowClientPanel();
      } else if (id == ID_BTN2) {
        ShowClientPanel();
      }
      break;

    case STATE_SEARCH_ORDERS:
      if (id == ID_BTN1) {
        // Perform search
        char searchChar[10];
        GetWindowText(hwndSearchInput, searchChar, sizeof(searchChar));

        if (strlen(searchChar) == 0) {
          MessageBox(hwndMain, "Please enter a character to search.", "Error",
                     MB_OK | MB_ICONERROR);
          break;
        }

        char search_char = searchChar[0];
        char lower_char = (char)tolower(search_char);
        char upper_char = (char)toupper(search_char);
        int found = 0;

        char results[2000];
        sprintf(results, "Search results for '%c':\n\n", search_char);

        for (int i = 0; i < userlist; i++) {
          if (userlog[i]->hasorder == 1) {
            if ((userlog[i]->lastname[0] == lower_char) ||
                (userlog[i]->lastname[0] == upper_char)) {
              found++;
              char temp[300];
              sprintf(temp, "Order #%d | %s %s | %s %d, %d | %s (%.2f EUR)\n",
                      userlog[i]->ordernum, userlog[i]->name,
                      userlog[i]->lastname, userlog[i]->street,
                      userlog[i]->strnum, userlog[i]->pcode, userlog[i]->pizza,
                      userlog[i]->price);
              strcat(results, temp);
            }
          }
        }

        if (found == 0) {
          char noResults[100];
          sprintf(noResults, "No orders found for lastname starting with '%c'.",
                  search_char);
          strcat(results, noResults);
        } else {
          char foundMsg[50];
          sprintf(foundMsg, "\nFound %d order(s).", found);
          strcat(results, foundMsg);
        }

        MessageBox(hwndMain, results, "Search Results",
                   MB_OK | MB_ICONINFORMATION);
      } else if (id == ID_BTN2) {
        ShowAdminPanel();
      }
      break;
    }
    return 0;
  }
  return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void ClearControls() {
  HWND hwndChild = GetWindow(hwndMain, GW_CHILD);
  while (hwndChild != NULL) {
    HWND hwndNext = GetWindow(hwndChild, GW_HWNDNEXT);
    DestroyWindow(hwndChild);
    hwndChild = hwndNext;
  }
  hwndUsername = hwndPassword = hwndOutput = NULL;
  hwndFirstName = hwndLastName = hwndStreet = hwndStreetNum = hwndPostalCode =
      NULL;
  hwndSearchInput = NULL;
  hwndBtn1 = hwndBtn2 = hwndBtn3 = hwndBtn4 = hwndBtn5 = NULL;
  hwndLabel1 = hwndLabel2 = hwndLabel3 = hwndLabel4 = hwndLabel5 = NULL;
  InvalidateRect(hwndMain, NULL, TRUE);
  UpdateWindow(hwndMain);
}

void ShowMainMenu() {
  currentState = STATE_MAIN_MENU;
  ClearControls();
  hwndOutput = CreateWindow(
      "STATIC", "Welcome to Demoup Pizza Ordering System\n\nSelect an option:",
      WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 50, 540, 60, hwndMain,
      (HMENU)ID_OUTPUT, NULL, NULL);
  hwndBtn1 =
      CreateWindow("BUTTON", "Admin Login",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 200, 150,
                   180, 45, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 =
      CreateWindow("BUTTON", "Client Portal",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 200, 205,
                   180, 45, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  SetFocus(hwndBtn1);
}

void ShowAdminLogin() {
  currentState = STATE_ADMIN_LOGIN;
  ClearControls();
  hwndOutput =
      CreateWindow("STATIC", "Admin Login", WS_VISIBLE | WS_CHILD | SS_CENTER,
                   20, 40, 540, 30, hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);
  hwndLabel1 =
      CreateWindow("STATIC", "Username:", WS_VISIBLE | WS_CHILD | SS_RIGHT, 80,
                   100, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndUsername = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 190, 98,
      220, 24, hwndMain, (HMENU)ID_USERNAME, NULL, NULL);
  hwndLabel2 =
      CreateWindow("STATIC", "Password:", WS_VISIBLE | WS_CHILD | SS_RIGHT, 80,
                   140, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndPassword =
      CreateWindow("EDIT", "",
                   WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD |
                       ES_AUTOHSCROLL | WS_TABSTOP,
                   190, 138, 220, 24, hwndMain, (HMENU)ID_PASSWORD, NULL, NULL);

  hwndBtn1 = CreateWindow(
      "BUTTON", "Login", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON | WS_TABSTOP,
      190, 190, 100, 35, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 = CreateWindow(
      "BUTTON", "Back", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 300,
      190, 110, 35, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  SetFocus(hwndUsername);
}

void ShowAdminPanel() {
  currentState = STATE_ADMIN_PANEL;
  ClearControls();
  char notifText[100];
  sprintf(notifText, "Admin Panel\n\nPending Registrations: %d", notif);
  hwndOutput =
      CreateWindow("STATIC", notifText, WS_VISIBLE | WS_CHILD | SS_CENTER, 20,
                   40, 540, 60, hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);
  hwndBtn1 =
      CreateWindow("BUTTON", "Notifications",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 120,
                   260, 45, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 =
      CreateWindow("BUTTON", "View All Orders",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 175,
                   260, 45, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  hwndBtn3 =
      CreateWindow("BUTTON", "Search Orders",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 230,
                   260, 45, hwndMain, (HMENU)ID_BTN3, NULL, NULL);
  hwndBtn4 =
      CreateWindow("BUTTON", "Exit to Main Menu",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 285,
                   260, 45, hwndMain, (HMENU)ID_BTN4, NULL, NULL);
  SetFocus(hwndBtn1);
}

void ShowClientChoice() {
  currentState = STATE_CLIENT_CHOICE;
  ClearControls();
  hwndOutput = CreateWindow("STATIC", "Client Portal\n\nSelect an option:",
                            WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 50, 540, 60,
                            hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);
  hwndBtn1 = CreateWindow(
      "BUTTON", "Register", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
      200, 140, 180, 45, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 = CreateWindow(
      "BUTTON", "Login", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
      200, 195, 180, 45, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  hwndBtn3 = CreateWindow(
      "BUTTON", "Back", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 200,
      250, 180, 45, hwndMain, (HMENU)ID_BTN3, NULL, NULL);
  SetFocus(hwndBtn1);
}

void ShowClientRegister() {
  currentState = STATE_CLIENT_REGISTER;
  ClearControls();
  hwndOutput = CreateWindow(
      "STATIC", "Client Registration\n\nEnter your desired username:",
      WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 40, 540, 60, hwndMain,
      (HMENU)ID_OUTPUT, NULL, NULL);
  hwndLabel1 =
      CreateWindow("STATIC", "Username:", WS_VISIBLE | WS_CHILD | SS_RIGHT, 80,
                   130, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndUsername = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 190, 128,
      220, 24, hwndMain, (HMENU)ID_USERNAME, NULL, NULL);

  hwndBtn1 =
      CreateWindow("BUTTON", "Register",
                   WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON | WS_TABSTOP, 190,
                   180, 100, 35, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 = CreateWindow(
      "BUTTON", "Back", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 300,
      180, 110, 35, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  SetFocus(hwndUsername);
}

void ShowClientLogin() {
  currentState = STATE_CLIENT_LOGIN;
  ClearControls();
  hwndOutput =
      CreateWindow("STATIC", "Client Login", WS_VISIBLE | WS_CHILD | SS_CENTER,
                   20, 40, 540, 30, hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);
  hwndLabel1 =
      CreateWindow("STATIC", "Username:", WS_VISIBLE | WS_CHILD | SS_RIGHT, 80,
                   100, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndUsername = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 190, 98,
      220, 24, hwndMain, (HMENU)ID_USERNAME, NULL, NULL);
  hwndLabel2 =
      CreateWindow("STATIC", "Password:", WS_VISIBLE | WS_CHILD | SS_RIGHT, 80,
                   140, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndPassword =
      CreateWindow("EDIT", "",
                   WS_VISIBLE | WS_CHILD | WS_BORDER | ES_PASSWORD |
                       ES_AUTOHSCROLL | WS_TABSTOP,
                   190, 138, 220, 24, hwndMain, (HMENU)ID_PASSWORD, NULL, NULL);

  hwndBtn1 = CreateWindow(
      "BUTTON", "Login", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON | WS_TABSTOP,
      190, 190, 100, 35, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 = CreateWindow(
      "BUTTON", "Back", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 300,
      190, 110, 35, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  SetFocus(hwndUsername);
}

void ShowClientPanel() {
  currentState = STATE_CLIENT_PANEL;
  ClearControls();
  char welcome[150];
  sprintf(welcome, "Welcome, %s!\n\nWhat would you like to do?",
          userlog[currentUserIndex]->username);
  hwndOutput =
      CreateWindow("STATIC", welcome, WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 40,
                   540, 60, hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);
  hwndBtn1 =
      CreateWindow("BUTTON", "View Personal Info",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 120,
                   260, 45, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 =
      CreateWindow("BUTTON", "Order Pizza",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 175,
                   260, 45, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  hwndBtn3 =
      CreateWindow("BUTTON", "View My Orders",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 230,
                   260, 45, hwndMain, (HMENU)ID_BTN3, NULL, NULL);
  hwndBtn4 = CreateWindow(
      "BUTTON", "Logout", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
      160, 285, 260, 45, hwndMain, (HMENU)ID_BTN4, NULL, NULL);
  SetFocus(hwndBtn2);
}

void ShowOrderPizza() {
  currentState = STATE_ORDER_PIZZA;
  ClearControls();
  hwndOutput = CreateWindow("STATIC", "Order Pizza\n\nSelect your pizza:",
                            WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 40, 540, 60,
                            hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);
  hwndBtn1 =
      CreateWindow("BUTTON", "Margarita - 5.50 EUR",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 120,
                   260, 45, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 =
      CreateWindow("BUTTON", "Special - 7.00 EUR",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 175,
                   260, 45, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  hwndBtn3 =
      CreateWindow("BUTTON", "Barbecue - 6.50 EUR",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160, 230,
                   260, 45, hwndMain, (HMENU)ID_BTN3, NULL, NULL);
  hwndBtn4 = CreateWindow(
      "BUTTON", "Back", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 160,
      285, 260, 45, hwndMain, (HMENU)ID_BTN4, NULL, NULL);
  SetFocus(hwndBtn1);
}

void ShowViewOrders() {
  currentState = STATE_VIEW_ORDERS;
  ClearControls();
  char orders[2000] = "All Orders:\n\n";
  int hasOrders = 0;
  for (int i = 0; i < userlist; i++) {
    if (userlog[i]->hasorder) {
      char temp[300];
      sprintf(temp,
              "Order #%d | %s %s | %s %d, %d | %s (%.2f EUR)\nDate: %s\n\n",
              userlog[i]->ordernum, userlog[i]->name, userlog[i]->lastname,
              userlog[i]->street, userlog[i]->strnum, userlog[i]->pcode,
              userlog[i]->pizza, userlog[i]->price, userlog[i]->date);
      strcat(orders, temp);
      hasOrders = 1;
    }
  }
  if (!hasOrders)
    strcat(orders, "No orders yet.");

  hwndOutput =
      CreateWindow("EDIT", orders,
                   WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE |
                       ES_READONLY | WS_VSCROLL | ES_AUTOVSCROLL,
                   20, 20, 540, 350, hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);
  hwndBtn1 =
      CreateWindow("BUTTON", "Back to Admin Panel",
                   WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 200, 390,
                   180, 40, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  SetFocus(hwndBtn1);
}

void ShowNotifications() {
  currentState = STATE_NOTIFICATIONS;
  ClearControls();
  
  if (notif == 0) {
    hwndOutput = CreateWindow("STATIC", "No pending registrations.",
                              WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 100, 540, 30,
                              hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);
    hwndBtn2 = CreateWindow("BUTTON", "Back", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 
                            250, 200, 100, 35, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
    SetFocus(hwndBtn2);
    return;
  }

  // Title
  hwndOutput = CreateWindow("STATIC", "Registration Notifications - Select users to approve:",
                            WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 20, 540, 30,
                            hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);

  // List pending users with checkboxes
  int yPos = 60;
  int pendingCount = 0;
  
  for (int i = 0; i < userlist; i++) {
    if (userlog[i]->isclient == 0) {
      // Create checkbox for each pending user
      char checkboxText[100];
      sprintf(checkboxText, "%s (pending)", userlog[i]->username);
      
      CreateWindow("BUTTON", checkboxText,
                   WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX | WS_TABSTOP,
                   50, yPos, 250, 25, hwndMain, (HMENU)(UINT_PTR)(ID_CHECKBOX_BASE + i), NULL, NULL);
      
      yPos += 30;
      pendingCount++;
      
      if (pendingCount >= 8) break; // Limit display to prevent overflow
    }
  }

  // Buttons
  hwndBtn1 = CreateWindow("BUTTON", "Approve Selected",
                          WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 
                          50, yPos + 20, 120, 35, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  
  hwndBtn3 = CreateWindow("BUTTON", "Select All",
                          WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 
                          180, yPos + 20, 100, 35, hwndMain, (HMENU)ID_BTN3, NULL, NULL);
  
  hwndBtn4 = CreateWindow("BUTTON", "Approve All",
                          WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 
                          290, yPos + 20, 100, 35, hwndMain, (HMENU)ID_BTN4, NULL, NULL);
  
  hwndBtn2 = CreateWindow("BUTTON", "Back", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 
                          400, yPos + 20, 80, 35, hwndMain, (HMENU)ID_BTN2, NULL, NULL);
  
  SetFocus(hwndBtn1);
}

void ShowEditInfo() {
  currentState = STATE_EDIT_INFO;
  ClearControls();

  char title[200];
  if (userlog[currentUserIndex]->hasinfo) {
    strcpy(title, "Edit Personal Information");
  } else {
    strcpy(title, "Enter Personal Information");
  }

  hwndOutput =
      CreateWindow("STATIC", title, WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 20,
                   540, 30, hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);

  // First Name
  hwndLabel1 =
      CreateWindow("STATIC", "First Name:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                   50, 70, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndFirstName = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 160, 68,
      200, 24, hwndMain, (HMENU)ID_FIRSTNAME, NULL, NULL);

  // Last Name
  hwndLabel2 =
      CreateWindow("STATIC", "Last Name:", WS_VISIBLE | WS_CHILD | SS_RIGHT, 50,
                   100, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndLastName = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 160, 98,
      200, 24, hwndMain, (HMENU)ID_LASTNAME, NULL, NULL);

  // Street
  hwndLabel3 =
      CreateWindow("STATIC", "Street:", WS_VISIBLE | WS_CHILD | SS_RIGHT, 50,
                   130, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndStreet = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 160, 128,
      200, 24, hwndMain, (HMENU)ID_STREET, NULL, NULL);

  // Street Number
  hwndLabel4 =
      CreateWindow("STATIC", "Street Number:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                   50, 160, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndStreetNum = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 160, 158,
      100, 24, hwndMain, (HMENU)ID_STREETNUM, NULL, NULL);

  // Postal Code
  hwndLabel5 =
      CreateWindow("STATIC", "Postal Code:", WS_VISIBLE | WS_CHILD | SS_RIGHT,
                   50, 190, 100, 20, hwndMain, NULL, NULL, NULL);
  hwndPostalCode = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 160, 188,
      100, 24, hwndMain, (HMENU)ID_POSTALCODE, NULL, NULL);

  // Fill existing data if available
  if (userlog[currentUserIndex]->hasinfo) {
    SetWindowText(hwndFirstName, userlog[currentUserIndex]->name);
    SetWindowText(hwndLastName, userlog[currentUserIndex]->lastname);
    SetWindowText(hwndStreet, userlog[currentUserIndex]->street);

    char temp[20];
    sprintf(temp, "%d", userlog[currentUserIndex]->strnum);
    SetWindowText(hwndStreetNum, temp);

    sprintf(temp, "%d", userlog[currentUserIndex]->pcode);
    SetWindowText(hwndPostalCode, temp);
  }

  // Buttons
  hwndBtn1 = CreateWindow(
      "BUTTON", "Save", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON | WS_TABSTOP,
      160, 230, 100, 35, hwndMain, (HMENU)ID_BTN1, NULL, NULL);
  hwndBtn2 = CreateWindow(
      "BUTTON", "Cancel", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
      270, 230, 100, 35, hwndMain, (HMENU)ID_BTN2, NULL, NULL);

  SetFocus(hwndFirstName);
}

void ShowSearchOrders() {
  currentState = STATE_SEARCH_ORDERS;
  ClearControls();

  hwndOutput = CreateWindow("STATIC",
                            "Search Orders by Last Name\n\nEnter the first "
                            "character of the last name:",
                            WS_VISIBLE | WS_CHILD | SS_CENTER, 20, 40, 540, 60,
                            hwndMain, (HMENU)ID_OUTPUT, NULL, NULL);

  hwndLabel1 = CreateWindow(
      "STATIC", "First Character:", WS_VISIBLE | WS_CHILD | SS_RIGHT, 100, 130,
      120, 20, hwndMain, NULL, NULL, NULL);

  hwndSearchInput = CreateWindow(
      "EDIT", "",
      WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | WS_TABSTOP, 230, 128,
      50, 24, hwndMain, (HMENU)ID_SEARCH_INPUT, NULL, NULL);

  hwndBtn1 = CreateWindow(
      "BUTTON", "Search", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON | WS_TABSTOP,
      200, 180, 100, 35, hwndMain, (HMENU)ID_BTN1, NULL, NULL);

  hwndBtn2 = CreateWindow(
      "BUTTON", "Back", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP, 310,
      180, 100, 35, hwndMain, (HMENU)ID_BTN2, NULL, NULL);

  SetFocus(hwndSearchInput);
}
