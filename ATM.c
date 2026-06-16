#include <stdio.h>
#include <string.h>

int getLastDigit(int number) 
{
    return number % 10;
}
struct Transfer 
{
	char name[50];
	int ID;
	
	
};

void main(void) 
{
    int ID, PASS, mon, Money = 0,Num1;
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

    if (PASS != 1234 )
	{
		for(int i=0;i<3;i++)
		{
			printf("Please enter Password: ");
			scanf("%d", &PASS);
		}
		 printf("Credit card has been charged\n");
	}
        
	else{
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
            scanf("%d", &mon);

            int lastDigit = getLastDigit(mon);
            if (lastDigit == 1 || lastDigit == 2 || lastDigit == 3 || lastDigit == 4|| lastDigit == 7|| lastDigit == 6|| lastDigit == 8|| lastDigit == 9)
			{
                printf("The denomination is not accepted\n");
                printf("Please take the card.\n");
				 break;
            } 
			else 
			{
                int Num;
                printf("Are you sure you want to deposit the amount %d?\n", mon);
                printf("1-Yes\n");
                printf("2-No\n");
                scanf("%d", &Num);
                if (Num == 1)
				{
                    printf("Deposit successful.\n\n\n");
                    Money += mon; 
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
			int mon;
			  printf("Only denominations of 5, 10, 20, 50, 100, and 200 are allowed\n");

			printf("Please enter the amount to withdraw.");
			scanf("%d",&mon);
				int lastDigit = getLastDigit(mon);
            if (lastDigit == 1 || lastDigit == 2 || lastDigit == 3 || lastDigit == 4|| lastDigit == 7|| lastDigit == 6|| lastDigit == 8|| lastDigit == 9)
			{
                printf("The amount is incorrect.\n");
                printf("Please take the card.\n");
				 break;
            } 
			
			else if (mon>Money)
			{
				printf("\n\nInsufficient funds.\n\n");
			}
			else if (mon<Money)
			{
				Money=Money-mon;
				 printf("\n\n withdraw successful.\n\n");
			}
		} 
		else if (Num1 == 3) 
		{
            printf("\n\n\nYou have in your account: %d$\n\n\n", Money);
        } 
		else if (Num1 == 4) 
		{
			int num;
			char mon;
            struct Transfer ahmed;
			struct Transfer mohamed;
			struct Transfer saher;
			struct Transfer ameer;
			struct Transfer kareem;

			strcpy(ahmed.name, "Ahmed");
			ahmed.ID = 1234;
			strcpy(mohamed.name, "Mohamed");
			mohamed.ID = 4321;
			strcpy(saher.name, "Saher");
			saher.ID = 0000;
			strcpy(ameer.name, "Ameer");
			ameer.ID = 1111;
			strcpy(kareem.name, "Kareem");
			kareem.ID = 2222;

			printf("Please select the person to whom you want to transfer the amount. ");
			printf("1-Kareem \n");
			printf("2-Ameer \n");
			printf("3-Mohamed \n");
			printf("4-Ahmed \n");
			printf("5-Saher \n");
			
			scanf("%d",&num);
			
			
			if (num==1)
			{
            printf("Please enter the amount to transfer.");
			scanf("%ch",&mon);	
			 if (mon>Money)
			{
				printf("\n\n Insufficient funds.\n\n");
			}
			else if (mon<Money)
			{
				Money=Money-mon;
				 printf("\n\n transfer successful.\n\n");
			}			
			}
		else if (num==2)
			{
            printf("Please enter the amount to transfer.");
			scanf("%ch",&mon);	
			 if (mon>Money)
			{
				printf("\n\n Insufficient funds.\n\n");
			}
			else if (mon<Money)
			{
				Money=Money-mon;
				 printf("\n\n transfer successful.\n\n");
			}			
			}
		else if (num==3)
			{
            printf("Please enter the amount to transfer.");
			scanf("%ch",&mon);	
			 if (mon>Money)
			{
				printf("\n\n Insufficient funds.\n\n");
			}
			else if (mon<Money)
			{
				Money=Money-mon;
				 printf("\n\n transfer successful.\n\n");
			}			
			}
		else if (num==4)
			{
            printf("Please enter the amount to transfer.");
			scanf("%ch",&mon);	
			 if (mon>Money)
			{
				printf("\n\n Insufficient funds.\n\n");
			}
			else if (mon<Money)
			{
				Money=Money-mon;
				 printf("\n\n transfer successful.\n\n");
			}			
			}
			else if (num==5)
			{
            printf("Please enter the amount to transfer.");
			scanf("%ch",&mon);	
		 if (mon>Money)
			{
				printf("\n\n Insufficient funds.\n\n");
			}
		else if (mon<Money)
			{
				Money=Money-mon;
				 printf("\n\n transfer successful.\n\n");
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
	

}

 while (1); 
	}
        
    }

    

