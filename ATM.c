#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define MAX_USERS 50
#define USERS_FILE "users.txt"
#define TRANSACTIONS_FILE "transactions.txt"

struct User {
    int ID;
    int PIN;
    int status; // 1 = Active, 0 = Blocked
    int balance;
    char name[50];
};

struct User users[MAX_USERS];
int totalUsers = 0;
int loggedInUserIndex = -1;
int isArabic = 0; // 0 = English, 1 = Arabic

void clearScreen() {
    system("cls");
}

void printHeader() {
    clearScreen();
    printf("\n");
    printf("  =======================================================\n");
    printf("  ||                                                   ||\n");
    if(isArabic)
        printf("  ||                مرحباً بك في بنك مصر               ||\n");
    else
        printf("  ||               WELCOME TO BANQUE MISR              ||\n");
    printf("  ||                                                   ||\n");
    printf("  =======================================================\n\n");
}

int loadUsers() {
    FILE *file = fopen(USERS_FILE, "r");
    if (file == NULL) return 0;
    
    totalUsers = 0;
    while (fscanf(file, "%d %d %d %d %49[^\n]", 
                  &users[totalUsers].ID, 
                  &users[totalUsers].PIN, 
                  &users[totalUsers].status, 
                  &users[totalUsers].balance, 
                  users[totalUsers].name) != EOF) {
        totalUsers++;
    }
    fclose(file);
    return 1;
}

void saveUsers() {
    FILE *file = fopen(USERS_FILE, "w");
    if (file == NULL) return;
    for(int i = 0; i < totalUsers; i++) {
        fprintf(file, "%04d %d %d %d %s\n", users[i].ID, users[i].PIN, users[i].status, users[i].balance, users[i].name);
    }
    fclose(file);
}

void logTransaction(int id, const char* type, int amount) {
    FILE *file = fopen(TRANSACTIONS_FILE, "a");
    if (file == NULL) return;
    
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    
    fprintf(file, "%04d | %04d-%02d-%02d %02d:%02d:%02d | %s | %d\n", 
            id, tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec, type, amount);
    fclose(file);
}

void showMiniStatement(int targetId) {
    FILE *file = fopen(TRANSACTIONS_FILE, "r");
    if (file == NULL) return;
    
    char lines[100][100];
    int count = 0;
    char buffer[200];
    
    while(fgets(buffer, sizeof(buffer), file) != NULL) {
        int logId;
        sscanf(buffer, "%d |", &logId);
        if (logId == targetId) {
            strcpy(lines[count % 100], buffer);
            count++;
        }
    }
    fclose(file);
    
    int start = count > 5 ? count - 5 : 0;
    if(isArabic) printf("  [ كشف حساب مختصر - آخر 5 عمليات ]\n\n");
    else printf("  [ MINI STATEMENT - Last 5 Transactions ]\n\n");
    
    if (count == 0) {
        if(isArabic) printf("  لا يوجد عمليات سابقة.\n");
        else printf("  No previous transactions.\n");
    } else {
        for (int i = start; i < count; i++) {
            printf("  %s", lines[i % 100]);
        }
    }
    printf("\n");
}

int authenticateUser() {
    int ID, PIN;
    printHeader();
    if(isArabic) printf("  > أدخل رقم الحساب (ID): ");
    else printf("  > Please enter ID: ");
    scanf("%d", &ID);
    
    int userIndex = -1;
    for(int i=0; i<totalUsers; i++) {
        if(users[i].ID == ID) {
            userIndex = i;
            break;
        }
    }
    
    if (userIndex == -1) {
        if(isArabic) printf("\n  [!] الحساب غير موجود.\n");
        else printf("\n  [!] Account not found.\n");
        system("pause");
        return -1;
    }
    
    if (users[userIndex].status == 0) {
        if(isArabic) printf("\n  [!] هذا الحساب محظور. يرجى مراجعة البنك.\n");
        else printf("\n  [!] This account is blocked. Please contact the bank.\n");
        system("pause");
        return -1;
    }
    
    int attempts = 0;
    while (attempts < 3) {
        if(isArabic) printf("  > أدخل كلمة المرور: ");
        else printf("  > Please enter Password: ");
        scanf("%d", &PIN);
        
        if (users[userIndex].PIN == PIN) {
            return userIndex;
        } else {
            attempts++;
            if(isArabic) printf("  [!] كلمة مرور خاطئة.\n");
            else printf("  [!] Incorrect Password.\n");
        }
    }
    
    users[userIndex].status = 0; // Block account
    saveUsers();
    if(isArabic) printf("\n  [!] تم حظر الحساب بسبب تجاوز الحد المسموح من المحاولات.\n");
    else printf("\n  [!] Account has been blocked due to too many failed attempts.\n");
    system("pause");
    return -1;
}

void adminPanel() {
    int choice;
    do {
        printHeader();
        if(isArabic) {
            printf("  [ لوحة تحكم المسؤول ]\n\n");
            printf("  1. عرض جميع العملاء\n");
            printf("  2. فك حظر حساب\n");
            printf("  3. خروج من لوحة التحكم\n\n");
            printf("  > اختيارك: ");
        } else {
            printf("  [ ADMIN PANEL ]\n\n");
            printf("  1. List all users\n");
            printf("  2. Unblock account\n");
            printf("  3. Exit Admin Panel\n\n");
            printf("  > Your choice: ");
        }
        scanf("%d", &choice);
        
        if (choice == 1) {
            printHeader();
            if(isArabic) printf("  [ قائمة العملاء ]\n\n"); else printf("  [ USERS LIST ]\n\n");
            for(int i=0; i<totalUsers; i++) {
                printf("  ID: %04d | Name: %-10s | Balance: %-6d | Status: %s\n", 
                       users[i].ID, users[i].name, users[i].balance, 
                       users[i].status == 1 ? (isArabic?"نشط":"Active") : (isArabic?"محظور":"Blocked"));
            }
            printf("\n");
            system("pause");
        } else if (choice == 2) {
            int targetID;
            if(isArabic) printf("  > أدخل رقم الحساب (ID) لفك الحظر: ");
            else printf("  > Enter Account ID to unblock: ");
            scanf("%d", &targetID);
            
            int found = 0;
            for(int i=0; i<totalUsers; i++) {
                if(users[i].ID == targetID) {
                    users[i].status = 1;
                    saveUsers();
                    found = 1;
                    if(isArabic) printf("  [+] تم فك الحظر بنجاح.\n");
                    else printf("  [+] Account unblocked successfully.\n");
                    break;
                }
            }
            if (!found) {
                if(isArabic) printf("  [!] الحساب غير موجود.\n");
                else printf("  [!] Account not found.\n");
            }
            system("pause");
        }
    } while (choice != 3);
}

int main() {
    // Set console output to UTF-8 for Arabic support
    SetConsoleOutputCP(CP_UTF8);
    
    if (!loadUsers()) {
        printf("Error: Could not load users database.\n");
        return 1;
    }

    int langChoice;
    clearScreen();
    printf("\n  =======================================================\n");
    printf("  1. English\n");
    printf("  2. العربية\n");
    printf("  =======================================================\n");
    printf("  > ");
    scanf("%d", &langChoice);
    isArabic = (langChoice == 2) ? 1 : 0;

    while(1) {
        loggedInUserIndex = authenticateUser();
        if (loggedInUserIndex == -1) {
            continue; // Go back to login if failed
        }
        
        if (users[loggedInUserIndex].ID == 0) {
            adminPanel();
            continue;
        }

        int Num1, amount;
        do {
            printHeader();
            if(isArabic) {
                printf("  مرحباً بك، %s\n\n", users[loggedInUserIndex].name);
                printf("  -------------------------------------------------------\n");
                printf("  |                  القائمة الرئيسية                   |\n");
                printf("  -------------------------------------------------------\n");
                printf("  |  1. إيداع                                           |\n");
                printf("  |  2. سحب                                             |\n");
                printf("  |  3. استعلام عن الرصيد                               |\n");
                printf("  |  4. تحويل نقدي                                      |\n");
                printf("  |  5. كشف حساب مختصر                                  |\n");
                printf("  |  6. تسجيل الخروج                                    |\n");
                printf("  -------------------------------------------------------\n");
                printf("\n  > اختيارك: ");
            } else {
                printf("  Welcome, %s\n\n", users[loggedInUserIndex].name);
                printf("  -------------------------------------------------------\n");
                printf("  |                  MAIN MENU                          |\n");
                printf("  -------------------------------------------------------\n");
                printf("  |  1. Deposit                                         |\n");
                printf("  |  2. Withdrawal                                      |\n");
                printf("  |  3. Balance Inquiry                                 |\n");
                printf("  |  4. Transfer                                        |\n");
                printf("  |  5. Mini Statement                                  |\n");
                printf("  |  6. Logout                                          |\n");
                printf("  -------------------------------------------------------\n");
                printf("\n  > Your choice: ");
            }
            
            scanf("%d", &Num1);

            if (Num1 == 1) {
                printHeader();
                if(isArabic) printf("  [ إيداع ]\n\n  > أدخل المبلغ: ");
                else printf("  [ DEPOSIT ]\n\n  > Please deposit the amount: ");
                scanf("%d", &amount);
                
                if (amount <= 0 || amount % 5 != 0) {
                    if(isArabic) printf("\n  [!] الفئات غير مقبولة.\n");
                    else printf("\n  [!] Denomination not accepted.\n");
                } else {
                    users[loggedInUserIndex].balance += amount;
                    saveUsers();
                    logTransaction(users[loggedInUserIndex].ID, isArabic ? "إيداع":"Deposit", amount);
                    if(isArabic) printf("\n  [+] تمت عملية الإيداع بنجاح.\n");
                    else printf("\n  [+] Deposit successful.\n");
                }
                system("pause");
            }
            else if (Num1 == 2) {
                printHeader();
                if(isArabic) printf("  [ سحب ]\n\n  > أدخل المبلغ: ");
                else printf("  [ WITHDRAWAL ]\n\n  > Please enter the amount to withdraw: ");
                scanf("%d", &amount);
                
                if (amount <= 0 || amount % 5 != 0) {
                    if(isArabic) printf("\n  [!] المبلغ غير صحيح.\n");
                    else printf("\n  [!] Invalid amount.\n");
                } else if (amount > users[loggedInUserIndex].balance) {
                    if(isArabic) printf("\n  [!] رصيد غير كافٍ.\n");
                    else printf("\n  [!] Insufficient funds.\n");
                } else {
                    users[loggedInUserIndex].balance -= amount;
                    saveUsers();
                    logTransaction(users[loggedInUserIndex].ID, isArabic ? "سحب ":"Withdraw", amount);
                    if(isArabic) printf("\n  [-] تمت عملية السحب بنجاح.\n");
                    else printf("\n  [-] Withdraw successful.\n");
                }
                system("pause");
            }
            else if (Num1 == 3) {
                printHeader();
                if(isArabic) {
                    printf("  [ استعلام عن الرصيد ]\n\n");
                    printf("  الرصيد المتاح: %d $\n\n", users[loggedInUserIndex].balance);
                } else {
                    printf("  [ BALANCE INQUIRY ]\n\n");
                    printf("  Available Balance: %d $\n\n", users[loggedInUserIndex].balance);
                }
                system("pause");
            }
            else if (Num1 == 4) {
                printHeader();
                if(isArabic) printf("  [ تحويل نقدي ]\n\n"); else printf("  [ TRANSFER ]\n\n");
                
                int targetID;
                if(isArabic) printf("  > أدخل رقم حساب (ID) المحول إليه: ");
                else printf("  > Enter target Account ID: ");
                scanf("%d", &targetID);
                
                int targetIndex = -1;
                for(int i=0; i<totalUsers; i++) {
                    if(users[i].ID == targetID && users[i].ID != users[loggedInUserIndex].ID && users[i].ID != 0) {
                        targetIndex = i;
                        break;
                    }
                }
                
                if (targetIndex == -1) {
                    if(isArabic) printf("\n  [!] الحساب غير موجود.\n");
                    else printf("\n  [!] Target account not found.\n");
                } else {
                    if(isArabic) printf("  > أدخل المبلغ المراد تحويله إلى %s: ", users[targetIndex].name);
                    else printf("  > Enter amount to transfer to %s: ", users[targetIndex].name);
                    scanf("%d", &amount);
                    
                    if (amount <= 0) {
                        if(isArabic) printf("\n  [!] مبلغ غير صحيح.\n"); else printf("\n  [!] Invalid amount.\n");
                    } else if (amount > users[loggedInUserIndex].balance) {
                        if(isArabic) printf("\n  [!] رصيد غير كافٍ.\n"); else printf("\n  [!] Insufficient funds.\n");
                    } else {
                        users[loggedInUserIndex].balance -= amount;
                        users[targetIndex].balance += amount;
                        saveUsers();
                        logTransaction(users[loggedInUserIndex].ID, isArabic?"تحويل صاد":"Transfer-Out", amount);
                        logTransaction(users[targetIndex].ID, isArabic?"تحويل وارد":"Transfer-In", amount);
                        if(isArabic) printf("\n  [+] تمت عملية التحويل بنجاح.\n");
                        else printf("\n  [+] Transfer successful.\n");
                    }
                }
                system("pause");
            }
            else if (Num1 == 5) {
                printHeader();
                showMiniStatement(users[loggedInUserIndex].ID);
                system("pause");
            }
            else if (Num1 == 6) {
                if(isArabic) printf("\n  شكراً لاستخدامك بنك مصر! تم تسجيل الخروج.\n\n");
                else printf("\n  Thank you for using Banque Misr! Logged out.\n\n");
                system("pause");
                break; // Break the inner loop to log out and go to the outer while(1) auth loop
            }
        } while(1);
    }

    return 0;
}
