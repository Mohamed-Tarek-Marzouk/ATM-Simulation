#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void clearScreen() {
    // Use "cls" for Windows, "clear" for Linux/Mac. Since OS is windows, we use cls.
    system("cls");
}

void printHeader() {
    clearScreen();
    printf("\n");
    printf("  =======================================================\n");
    printf("  ||                                                   ||\n");
    printf("  ||               WELCOME TO BANQUE MISR              ||\n");
    printf("  ||                                                   ||\n");
    printf("  =======================================================\n\n");
}

void printMenu() {
    printf("  -------------------------------------------------------\n");
    printf("  |                  MAIN MENU                          |\n");
    printf("  -------------------------------------------------------\n");
    printf("  |  1. Deposit                                         |\n");
    printf("  |  2. Withdrawal                                      |\n");
    printf("  |  3. Balance Inquiry                                 |\n");
    printf("  |  4. Transfer                                        |\n");
    printf("  |  5. Exit                                            |\n");
    printf("  -------------------------------------------------------\n");
    printf("\n  Please select an operation: ");
}

int getLastDigit(int number) 
{
    return number % 10;
}

// Struct to hold user data
struct User {
    char name[50];
    int ID;
};

// Global array of users we can transfer to
struct User users[5] = {
    {"Kareem", 2222},
    {"Ameer", 1111},
    {"Mohamed", 4321},
    {"Ahmed", 1234},
    {"Saher", 0000}
};

int main() 
{
    int ID, PASS, amount, Money = 0, Num1;
    
    printHeader();
    printf("  [ Information of your card ]\n\n");

    printf("  > Please enter ID: ");
    scanf("%d", &ID);

    printf("  > Please enter Password: ");
    scanf("%d", &PASS);

    if (PASS != 1234)
    {
        for(int i = 0; i < 3; i++)
        {
            printf("\n  [!] Incorrect Password.\n");
            printf("  > Please enter Password again: ");
            scanf("%d", &PASS);
            if(PASS == 1234) {
                break;
            }
        }
        
        if (PASS != 1234) {
             printf("\n  [!] Credit card has been blocked. Please contact the bank.\n\n");
             system("pause");
             return 0; 
        }
    }
        
    do
    {
        printHeader();
        printMenu();
        scanf("%d", &Num1);

        if (Num1 == 1)
        {
            printHeader();
            printf("  [ DEPOSIT ]\n\n");
            printf("  * Only denominations of 5, 10, 20, 50, 100, and 200 are allowed.\n\n");
            printf("  > Please deposit the amount: ");
            scanf("%d", &amount);

            int lastDigit = getLastDigit(amount);
            if (lastDigit == 1 || lastDigit == 2 || lastDigit == 3 || lastDigit == 4 || lastDigit == 7 || lastDigit == 6 || lastDigit == 8 || lastDigit == 9)
            {
                printf("\n  [!] The denomination is not accepted.\n");
                printf("  [!] Please take the card.\n\n");
                system("pause");
                break;
            } 
            else 
            {
                int Num;
                printf("\n  Are you sure you want to deposit the amount %d?\n", amount);
                printf("  1. Yes\n");
                printf("  2. No\n");
                printf("\n  > Your choice: ");
                scanf("%d", &Num);
                
                if (Num == 1)
                {
                    printf("\n  [+] Deposit successful.\n\n");
                    Money += amount; 
                } 
                else if (Num == 2) 
                {
                    printf("\n  Thank you for using Banque Misr.\n");
                    printf("  Please take the card.\n\n");
                    system("pause");
                    break;
                } 
                else 
                {
                    printf("\n  [!] You chose incorrectly.\n");
                    printf("  [!] Please take the card.\n\n");   
                    system("pause");
                    break;  
                }
            }
        }
        else if (Num1 == 2) 
        {
            printHeader();
            printf("  [ WITHDRAWAL ]\n\n");
            printf("  * Only denominations of 5, 10, 20, 50, 100, and 200 are allowed.\n\n");
            printf("  > Please enter the amount to withdraw: ");
            scanf("%d", &amount);
            
            int lastDigit = getLastDigit(amount);
            if (lastDigit == 1 || lastDigit == 2 || lastDigit == 3 || lastDigit == 4 || lastDigit == 7 || lastDigit == 6 || lastDigit == 8 || lastDigit == 9)
            {
                printf("\n  [!] The amount is incorrect.\n");
                printf("  [!] Please take the card.\n\n");
                system("pause");
                break;
            } 
            else if (amount > Money)
            {
                printf("\n  [!] Insufficient funds.\n\n");
            }
            else if (amount <= Money) 
            {
                Money = Money - amount;
                printf("\n  [-] Withdraw successful. Please take your cash.\n\n");
            }
        } 
        else if (Num1 == 3) 
        {
            printHeader();
            printf("  [ BALANCE INQUIRY ]\n\n");
            printf("  ======================================\n");
            printf("      Available Balance: %d $\n", Money);
            printf("  ======================================\n\n");
        } 
        else if (Num1 == 4) 
        {
            int num;
            printHeader();
            printf("  [ TRANSFER ]\n\n");
            printf("  Please select the person to whom you want to transfer:\n");
            printf("  -------------------------------------------------------\n");
            for(int i = 0; i < 5; i++) {
                printf("  %d. %s \n", i+1, users[i].name);
            }
            printf("  -------------------------------------------------------\n");
            printf("\n  > Your choice: ");
            
            scanf("%d", &num);
            
            if (num >= 1 && num <= 5)
            {
                printf("\n  > Please enter the amount to transfer to %s: ", users[num-1].name);
                scanf("%d", &amount);    
                
                if (amount > Money)
                {
                    printf("\n  [!] Insufficient funds.\n\n");
                }
                else if (amount <= Money) 
                {
                    Money = Money - amount;
                    printf("\n  [+] Transfer successful to %s.\n\n", users[num-1].name);
                }            
            }
            else 
            {
                printf("\n  [!] You chose incorrectly.\n");
                printf("  [!] Please take the card.\n\n");
                system("pause");
                break;
            }
        }
        else if (Num1 == 5)
        {
            printf("\n  Thank you for using Banque Misr! Exiting the program.\n\n");
            break;
        }
        else 
        {
            printf("\n  [!] You chose incorrectly.\n");
            printf("  [!] Please take the card.\n\n");
            system("pause");
            break;
        }
        
        system("pause"); // Wait before refreshing screen
    } while (1); 

    return 0;
}
