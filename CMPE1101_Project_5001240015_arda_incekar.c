#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define MAX_ACCOUNTS 100
struct Customer{
	char accountNumber[11];
	char tr_id[12];
	char name[20];
	char surname[20];
	float balance;
	char currency[4];
};
struct Customer customers[MAX_ACCOUNTS];
int customer_count=0;

void create_account();
void account_update();
void account_closure();
void account_inquiry();
void list_customers();
void money_transfer();
void bank_menu();

float get_exchange_rate(char* sender_currency, char* receiver_currency) 
{
	if (strcmp(sender_currency, receiver_currency) == 0) {
        return 1.0;
    }
    if (strcmp(sender_currency, "USD") == 0 && strcmp(receiver_currency, "TRY") == 0) {
        return 35.0; 
    }
    if (strcmp(sender_currency, "TRY") == 0 && strcmp(receiver_currency, "USD") == 0) {
        return 0.028;
    }
    if (strcmp(sender_currency, "EUR") == 0 && strcmp(receiver_currency, "TRY") == 0) {
        return 37.0;
    }
    if (strcmp(sender_currency, "TRY") == 0 && strcmp(receiver_currency, "EUR") == 0) {
        return 0.027;
    }
    if (strcmp(sender_currency, "USD") == 0 && strcmp(receiver_currency, "EUR") == 0) {
        return 0.96;
    }
    if (strcmp(sender_currency, "EUR") == 0 && strcmp(receiver_currency, "USD") == 0) {
        return 1.04;
    }
    printf("Exchange rate not available.\n");
    return 0;
}

void create_account()
{		
	int i;
	
	if(customer_count==MAX_ACCOUNTS)
	{
		printf("Bank is full, can't create a new account.'");
	}
	
	struct Customer newcustomer;
	printf("Enter your TR id: \n");
	scanf("%11s", newcustomer.tr_id);
	printf("Enter your name: \n");
	scanf("%19s", newcustomer.name);
	printf("Enter your surname: \n");
	scanf("%20s", newcustomer.surname);
	printf("Enter your balance: \n");
	scanf("%f", &newcustomer.balance);
	printf("Enter your currency(USD,TRY,EUR): \n");
	scanf("%3s", newcustomer.currency);
	printf("Enter your account number(10 digits): \n");
	scanf("%10s", newcustomer.accountNumber);
	
	for(i=0;i<customer_count;i++){
		if(strcmp(customers[i].accountNumber,newcustomer.accountNumber)==0){
			printf("This account already in the bank.");
			return;
		}
	}
	customers[customer_count++]=newcustomer;
	printf("Your Account successfully created. \n");

	int answer;
	printf("If you want a receipt please press 1, \n");
	printf("If you don't want a receipt please press another integer: \n");
	scanf("%d", &answer);
	switch (answer){
		case 1: {
			FILE *file=fopen("new_account.txt","a");
			if (file){
				fprintf(file, "-----------------------------------\n");
				fprintf(file, "Name and Surname: %s %s\n", newcustomer.name, newcustomer.surname);
				fprintf(file, "Balance and Currency: %f %s\n", newcustomer.balance, newcustomer.currency);				
				fprintf(file, "TR id and Account Number: %s %s\n", newcustomer.tr_id, newcustomer.accountNumber);
				fprintf(file, "-----------------------------------\n");
				printf("receipt is created as new_account.txt \n");
				fclose(file);
			}
			else{
				printf("File isn't created.\n");
			}
			break;
		}
		default: {
			printf("...Exiting to the menu...\n");
			break;
		}
	}		
}
void account_update(){
	if (customer_count<1){
		printf("At least 1 customer is required to update. \n");
		return;
	}	
	char num[11];
	int i;
	
	printf("Enter a account number to update: \n");
	scanf("%10s", num);
	
	for(i=0;i<customer_count;i++){
		if(strcmp(customers[i].accountNumber, num)==1){
			printf("Invalid account.\n");
		}
		if(strcmp(customers[i].accountNumber, num)==0){
			printf("Enter your new TR id: \n");
			scanf("%s", customers[i].tr_id);
			printf("Enter your new name: \n");
			scanf("%s", customers[i].name);
			printf("Enter your new surname: \n");
			scanf("%s", customers[i].surname);
			printf("Enter your new balance: \n");
			scanf("%f", &customers[i].balance);
			printf("Enter your new currency(USD,TRY,EUR): \n");
			scanf("%s", customers[i].currency);
			
			printf("Your account successfully updated. \n");
			int answer;
			printf("If you want a receipt please press 1, \n");
			printf("If you don't want a receipt please press another integer: \n");
			scanf("%d", &answer);
			switch (answer){
				case 1: {
					FILE *file=fopen("account_updated.txt","a");
					if (file){
						fprintf(file, "-----------------------------------\n");
						fprintf(file, "Name and Surname: %s %s \n", customers[i].name, customers[i].surname);
						fprintf(file, "Balance and Currency: %f %s\n", customers[i].balance, customers[i].currency);				
						fprintf(file, "TR id and Account Number: %s %s\n", customers[i].tr_id, customers[i].accountNumber);
						fprintf(file, "-----------------------------------\n");
						printf("Receipt is created as account_updated.txt \n");
						fclose(file);
					}
					else{
					printf("File isn't created.\n");
					}
					break;
				}
				default:{
					printf("...Exiting to the menu...\n");
					break;
				}
			}
		}
	}
}

void account_closure(){
	if (customer_count<1){
		printf("At least 1 customer is required to close.\n");
		return;
	}	
	char num[11];
	int i, j;
	
	printf("Enter your account number to close: \n");
	scanf("%10s", num);
	
	for(i=0;i<customer_count;i++){
		if(strcmp(customers[i].accountNumber, num)==1){
			printf("Invalid account.\n");
		}
		if(strcmp(customers[i].accountNumber, num)==0){
			for(j=i;j<customer_count-1;j++){
				customers[j]=customers[j+1];
			}
			customer_count--;
			printf("Your account closed successfully.\n");
			int answer;
			printf("If you want a receipt please press 1, \n");
			printf("If you don't want a receipt please press another integer: \n");
			scanf("%d", &answer);
			switch (answer){
				case 1: {
					FILE *file=fopen("account_closed.txt","a");
					if (file){
						fprintf(file, "-----------------------------------\n");
						fprintf(file, "Name and Surname: %s %s\n", customers[i].name, customers[i].surname);
						fprintf(file, "Balance and Currency: %f %s\n", customers[i].balance, customers[i].currency);				
						fprintf(file, "TR id and Account Number: %s %s\n", customers[i].tr_id, customers[i].accountNumber);
						fprintf(file, "Your account closed successfully.\n");
						fprintf(file, "-----------------------------------\n");
						printf("Receipt is created as account_closed.txt \n");
						fclose(file);
					}
					else{
						printf("File isn't created.\n");
					}
					break;
				}
				default: {
					printf("...Exiting to the menu...\n");
					break;
				}
			}		
		}	
	}
}

void account_inquiry(){
	if (customer_count<1){
		printf("At least 1 customer is required to inquire.\n");
		return;
	}
	char num[11];
	int i;
	printf("Enter your account number to inquire: \n");
	scanf("%10s", num);
	for(i=0;i<customer_count;i++){
		if(strcmp(customers[i].accountNumber, num)==0){
			printf("TR id: %s\n", customers[i].tr_id);
			printf("Name: %s\n", customers[i].name);
			printf("Surname: %s\n", customers[i].surname);
			printf("Balance: %f\n", customers[i].balance);
			printf("Currency: %s\n", customers[i].currency);
		}
		else{
			printf("Invalid account.\n");
		}
	}
}

void list_customers(){
	int i;
	if(customer_count==0){
		printf("No accounts available right now. \n");
	}
	for(i=0;i<customer_count;i++){
		printf("Account number:%s\n", customers[i].accountNumber);
		printf("Name and Surname:%s %s\n", customers[i].name, customers[i].surname);
		printf("Balance and Currency:%f %s\n", customers[i].balance, customers[i].currency);
		printf("TR id:%s\n", customers[i].tr_id);		
	}
}

void money_transfer(){
	if (customer_count<2) {
        printf("At least two customers are required for a transfer.\n");
        return;
    }
	char send[11], receive[11];
	int i, j;
	float amount;
	int sender_number=-1, receiver_number=-1;
	printf("Enter the sender account number: \n");
	scanf("%10s", send);
	printf("Enter the receiver account number: \n");
	scanf("%10s", receive);
	if (strcmp(send, receive)==0){
		printf("Cannot transfer to the same account.\n");
		return;
	}
	printf("Enter the amount of the transfer balance: \n");
	scanf("%f", &amount);
	for(i=0;i<customer_count;i++){
		if(strcmp(customers[i].accountNumber, send)==0){
			sender_number=i;
		}
	}
	for (j=0;j<customer_count;j++){
		if(strcmp(customers[j].accountNumber, receive)==0){
			receiver_number=j;
		}
	}
	if(sender_number==-1 || receiver_number==-1){
		printf("Invalid account numbers.\n");
		return;
	}
	float exchange_rate	=get_exchange_rate( customers[sender_number].currency, customers[receiver_number].currency);
	if(exchange_rate==0){
		printf("Transfer failed because of the exchange rate. \n");
	}
	
	float real_amount= amount*exchange_rate;
	if(customers[sender_number].balance<amount){
		printf("insufficient balance.\n");
		return;
	}
	customers[sender_number].balance-=amount;
	customers[receiver_number].balance+=real_amount;
	printf("Transfer Successful.\n");
	int answer;
	printf("If you want a receipt please press 1, \n");
	printf("If you don't want a receipt please press another integer: \n");
	scanf("%d", &answer);
	switch(answer){
		case 1:{
			FILE *file=fopen("money_transfer_receipt.txt","a");
			if (file){
				fprintf(file, "-----------------------------------\n");
				fprintf(file, "Sender: %s %s \n",	customers[sender_number].name, customers[sender_number].surname);
				fprintf(file, "Receiver: %s %s\n", customers[receiver_number].name, customers[receiver_number].surname);				
				fprintf(file, "Amount transferred: %.2f %s\n", amount, customers[sender_number].currency);
				fprintf(file, "Amount received: %.2f %s\n", real_amount, customers[receiver_number].currency);
				fprintf(file, "-----------------------------------\n");
				printf("Receipt is created as money_transfer_receipt.txt \n");
				fclose(file);
			}
			else{
				printf("File isn't created.\n");
			}
			break;
		}
		default:{
			printf("...Exiting to the menu...\n");
			break;
		}
	}		
}
void bank_menu()
{
	printf("\n-----Bank Menu-----\n");
	printf("1. Create Account\n");
	printf("2. Account Update\n");
	printf("3. Account Closure\n");
	printf("4. Account Inquiry\n");
	printf("5. List of All Customers\n");
	printf("6. Money Transfer\n");
	printf("7. Exit\n");
}

int main()
{
	int number;
	while (1){
		bank_menu();
		scanf("%d", &number);
		switch(number)
		{
			case 1:
				create_account();
				break;
			case 2:
				account_update();
				break;
			case 3:
				account_closure();
				break;
			case 4:
				account_inquiry();
				break;
			case 5:
				list_customers();
				break;
			case 6:
				money_transfer();
				break;
			case 7:
				printf("...Exiting...\n");
				return 0;
			default:
				printf("Please enter a valid number. \n");
		}
	}
	return 0;
}
