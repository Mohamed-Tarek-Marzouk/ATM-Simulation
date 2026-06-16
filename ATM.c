#include <stdio.h>
#include <string.h>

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
    
    printf("*****************************************************\n");
    printf("*****************************************************\n");
    printf("****************Welcome to Bank Misr*****************\n");
    printf("*****************************************************\n");
    printf("*****************************************************\n\n\n");

    printf("Information of your card\n");

    printf("Please enter ID: ");
    scanf("%d", &ID);

    printf("Please enter Password: ");
    scanf("%d", &PASS);

    if (PASS != 1234)
    {
        for(int i = 0; i < 3; i++)
        {
            printf("Incorrect Password. Please enter Password again: ");
            scanf("%d", &PASS);
            if(PASS == 1234) {
                break; // Exit the loop if the password is correct
            }
        }
        
        // If password is still wrong after retries, block the card and exit
        if (PASS != 1234) {
             printf("Credit card has been blocked\n");
             return 0; 
        }
    }
        
    do
    {
        printf("\n\nPlease select the operation\n");
        printf("1-Deposit\n");
        printf("2-Withdrawal\n");
        printf("3-Balance Inquiry\n");
        printf("4-Transfer\n");
        printf("5-Exit\n");

        scanf("%d", &Num1);

        if (Num1 == 1)
        {
            printf("Only denominations of 5, 10, 20, 50, 100, and 200 are allowed\n");
            printf("Please deposit the amount: ");
            scanf("%d", &amount);

            int lastDigit = getLastDigit(amount);
            if (lastDigit == 1 || lastDigit == 2 || lastDigit == 3 || lastDigit == 4 || lastDigit == 7 || lastDigit == 6 || lastDigit == 8 || lastDigit == 9)
            {
                printf("The denomination is not accepted\n");
                printf("Please take the card.\n");
                break;
            } 
            else 
            {
                int Num;
                printf("Are you sure you want to deposit the amount %d?\n", amount);
                printf("1-Yes\n");
                printf("2-No\n");
                scanf("%d", &Num);
                if (Num == 1)
                {
                    printf("Deposit successful.\n\n\n");
                    Money += amount; 
                } 
                else if (Num == 2) 
                {
                    printf("Thank you for using Banque Misr.\n");
                    printf("Please take the card.\n");
                    break;
                } 
                else 
                {
                    printf("You chose incorrectly.\n");
                    printf("Please take the card.\n");   
                    break;  
                }
            }
        }
        else if (Num1 == 2) 
        {
            printf("Only denominations of 5, 10, 20, 50, 100, and 200 are allowed\n");
            printf("Please enter the amount to withdraw: ");
            scanf("%d", &amount);
            
            int lastDigit = getLastDigit(amount);
            if (lastDigit == 1 || lastDigit == 2 || lastDigit == 3 || lastDigit == 4 || lastDigit == 7 || lastDigit == 6 || lastDigit == 8 || lastDigit == 9)
            {
                printf("The amount is incorrect.\n");
                printf("Please take the card.\n");
                break;
            } 
            else if (amount > Money)
            {
                printf("\n\nInsufficient funds.\n\n");
            }
            else if (amount <= Money) // Fixed from < to <=
            {
                Money = Money - amount;
                printf("\n\nWithdraw successful.\n\n");
            }
        } 
        else if (Num1 == 3) 
        {
            printf("\n\n\nYou have in your account: %d$\n\n\n", Money);
        } 
        else if (Num1 == 4) 
        {
            int num;
            
            printf("Please select the person to whom you want to transfer the amount: \n");
            for(int i = 0; i < 5; i++) {
                printf("%d-%s \n", i+1, users[i].name);
            }
            
            scanf("%d", &num);
            
            if (num >= 1 && num <= 5)
            {
                printf("Please enter the amount to transfer to %s: ", users[num-1].name);
                scanf("%d", &amount);    
                
                if (amount > Money)
                {
                    printf("\n\nInsufficient funds.\n\n");
                }
                else if (amount <= Money) // Fixed from < to <=
                {
                    Money = Money - amount;
                    printf("\n\nTransfer successful to %s.\n\n", users[num-1].name);
                }            
            }
            else 
            {
                printf("You chose incorrectly.\n");
                printf("Please take the card.\n");
                break;
            }
        }
        else if (Num1 == 5)
        {
            printf("Exiting the program.\n");
            break;
        }
        else 
        {
            printf("You chose incorrectly.\n");
            printf("Please take the card.\n");
            break;
        }
    } while (1); 

    return 0;
}
