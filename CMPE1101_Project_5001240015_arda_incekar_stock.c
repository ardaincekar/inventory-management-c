#include<stdio.h>
#include<string.h>

#define MAX_PRODUCTS 100

struct Product{
	char barcode_number[14];
	char name[20];
	char brand[20];
	int quantity;
	float selling_price;
	float buying_price;
	char currency[4];
};
struct Product products[MAX_PRODUCTS];
int product_count=0;

void new_product();
void update_product();
void delete_product();
void inquir_product();
void list_products();
void purchase();
void sale();
void receipt_product();

void new_product()
{
	int i;
	
	if(product_count==MAX_PRODUCTS)
	{
		printf("Stocks are full. \n");
	}
	struct Product newproduct;
	printf("Enter your product's barcode number(13 digits): \n");
	scanf("%13s", newproduct.barcode_number);
	printf("Enter your product's name: \n");
	scanf("%19s", newproduct.name);
	printf("Enter your product's brand: \n");
	scanf("%19s", newproduct.brand);
	printf("Enter your product's quantity: \n");
	scanf("%d", &newproduct.quantity);
	printf("Enter your product's purchase price: \n");
	scanf("%f", &newproduct.selling_price);
	printf("Enter your products's sale price: \n");
	scanf("%f", &newproduct.buying_price);
	printf("Enter your product's price currency(USD,TRY,EUR): \n");
	scanf("%3s", newproduct.currency);
	
	for(i=0;i<product_count;i++)
	{
		if(strcmp(newproduct.barcode_number, products[i].barcode_number)==0)
		{
			printf("This product already in the stock. \n");
			return;
		}
	}
	products[product_count++]=newproduct;
	printf("Your product successfully created. \n");
}

void update_product()
{
	if(product_count<1)
	{
		printf("There must be at least \n"); 
		printf("1 product in the stock \n");
		return;
	}
	char num[14];
	int i;
	printf("Enter the barcode number of the product that you want to update(13 digits): \n");
	scanf("%13s", num);
	
	for(i=0;i<product_count;i++)
	{
		if(strcmp(num, products[i].barcode_number)==1)
		{
			printf("This product isn't in the stock. \n");	
		}
		else if(strcmp(num, products[i].barcode_number)==0)
		{
			printf("Enter your product's new name: \n");
			scanf("%19s", products[i].name);
			printf("Enter your product's new brand: \n");
			scanf("%19s", products[i].brand);
			printf("Enter your product's new quantity: \n");
			scanf("%d", &products[i].quantity);
			printf("Enter your product's new selling price: \n");
			scanf("%f", &products[i].selling_price);
			printf("Enter your product's new buying price: \n");
			scanf("%f", &products[i].buying_price);
			printf("Enter your product's new price currency(USD,TRY,EUR): \n");
			scanf("%3s", products[i].currency);
			printf("Your product is successfully updated. \n");	
		}
	}
}

void delete_product()
{
	if (product_count<1){
		printf("There must be at least \n"); 
		printf("1 product in the stock \n");
		return;
	}	
	char num[14];
	int i, j;
	
	printf("Enter the barcode number of the product that you want to delete(13 digits): \n");
	scanf("%13s", num);
	
	for(i=0;i<product_count;i++)
	{
		if(strcmp(products[i].barcode_number, num)==0)
		{
			for(j=i;j<product_count-1;j++)
			{
				products[j]=products[j+1];
			}
			product_count--;
			printf("The product is deleted successfully from the stock. \n");
		}
		else{
			printf("This product isn't in the stock. \n");
		}
	}
}

void inquir_product()
{
	if(product_count<1){
		printf("There must be at least \n"); 
		printf("1 product in the stock \n");
		return;
	}
	char num[14];
	int i;
	printf("Enter the barcode number of the product that you want to inquir(13 digits): \n");
	scanf("%13s", num);
	for(i=0;i<product_count;i++){
		if(strcmp(products[i].barcode_number, num)==0){
			printf("\n\nName: %s\n", products[i].name);
			printf("Brand: %s\n", products[i].brand);
			printf("Quantity: %d\n", products[i].quantity);
			printf("Selling Price: %f %s\n", products[i].selling_price, products[i].currency);
			printf("Buying Price: %f %s\n\n\n", products[i].buying_price, products[i].currency);
		}
		else{
			printf("\n\nThis product isn't in the stock. \n\n\n");
		}
	}
}

void list_products()
{
	int i;
	if(product_count==0)
	{
		printf("Stock is empty right now. \n");
	}
	for(i=0;i<product_count;i++){
		printf("\n\nProduct Number %d\n", i+1);
		printf("Barcode Number:%s\n", products[i].barcode_number);
		printf("Name and Brand:%s %s\n", products[i].name, products[i].brand);
		printf("Selling Price | Buying Price: %f %s | %f %s\n", products[i].selling_price, products[i].currency, products[i].buying_price, products[i].currency);
		printf("Quantity:%d\n\n", products[i].quantity);		
	}
}

void purchase()
{
	if(product_count==0)
	{
		printf("Stock is empty right now. \n");
	}
	char num[14];
	int i;
	printf("Enter the barcode number of the product that you want to buy(13 digits): \n");
	scanf("%13s", &num);
	for(i=0;i<product_count;i++){
		if(strcmp(products[i].barcode_number, num)==0){
			int sell_quantity;
			printf("Enter your quantity of products for buying: ");
			scanf("%d", &sell_quantity);
			if(products[i].quantity<sell_quantity)
			{
				printf("There are only %d of this product so enter a valid value. \n", products[i].quantity);
				return;
			}
			products[i].quantity-=sell_quantity;
			float lastcost=sell_quantity*products[i].selling_price;
			FILE* file=fopen("Purchase.txt","a");
			if(file)
			{
				fprintf(file,"------------------------------------------------\n");
				fprintf(file,"%d products successfully bought from the stock. \n", sell_quantity);
				fprintf(file,"Cost of your purchase:- %f %s\n", lastcost, products[i].currency);
				fprintf(file,"------------------------------------------------\n");
				printf("Your Purchase Process completed successfully.  \n");
				printf("Receipt is created as Purchase.txt\n");
				fclose(file);
			}
			else
			{
				printf("Your receipt can't be created \n");
			}
		}
	}
}

void sale()
{
	if(product_count==0)
	{
		printf("Stock is empty right now. \n");
	}
	char num[14];
	int i;
	printf("Enter the barcode number of the product that you want to sell(13 digits): \n");
	scanf("%13s", &num);
	for(i=0;i<product_count;i++){
		if(strcmp(products[i].barcode_number, num)==0){
			int buy_quantity;
			printf("Enter your quantity of products for sale: ");
			scanf("%d", &buy_quantity);
			products[i].quantity+=buy_quantity;
			float lastcost=buy_quantity*products[i].buying_price;
			FILE* file=fopen("Sale.txt","a");
			if(file)
			{
				fprintf(file,"------------------------------------------------\n");
				fprintf(file,"%d products are successfully sold to the stock. \n", buy_quantity);
				fprintf(file,"Cost of your sale:+ %f %s\n", lastcost, products[i].currency);
				fprintf(file,"------------------------------------------------\n");
				printf("Your Sale Process completed successfully. \n");
				printf("Receipt is created as Sale.txt\n");
				fclose(file);
			}
			else
			{
				printf("Your receipt can't be created \n");
			}
		}
	}
}

void stock_management()
{
	printf("     Welcome to the Stock Management Menu!    \n");
	printf("1)Create Product\n");
	printf("2)Update Product\n");
	printf("3)Delete Product\n");
	printf("4)Inquir Product\n");
	printf("5)Stock List\n");
	printf("6)Purchase of Products\n");
	printf("7)Sale of Products\n");
	printf("8)Exit\n");
}
int main(){
	while(1)
	{
		int number;
		stock_management();
		scanf("%d", &number);
		switch(number)
		{
			case 1:
				new_product();
				break;
			case 2:
				update_product();
				break;
			case 3:
				delete_product();
				break;
			case 4:
				inquir_product();
				break;
			case 5:
				list_products();
				break;
			case 6:
				purchase();
				break;
			case 7:
				sale();
				break;
			case 8:
				printf("Exiting... \n");
				return 0;
			default:
				printf("Please enter a valid number \n");
				break;
		}
	}
}





