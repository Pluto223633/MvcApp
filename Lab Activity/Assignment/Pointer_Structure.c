/*#include <stdio.h>
#include <string.h>

struct CUSTOMER {

    char CustomerName[31];
    char Cust_Address[31];
    int ProductCount;
    float TotalBilling;

    struct PRODUCT{

        char Prod_Code[9];
        char Prod_Description[31];
        float unitPrice;
        int quantity;
        float amount;

    } PRODUCT[100];
};

void Record(struct CUSTOMER *rec);
void KOMPUTE(struct CUSTOMER *rec);

int main(){

    struct CUSTOMER client;

    printf("\t\t\tABC Hardware\n");

    Record(&client);
    KOMPUTE(&client);

    printf("\n\n");
    printf("\t\t\tABC HARDWARE COMPANY\n\n");

    printf("Receipt for Customer: %s\n", client.CustomerName);

    printf("Customer Address: %s\n", client.Cust_Address);

    printf("\n");

    printf("%-15s %-25s %-12s %-10s %-12s\n",
           "Product code",
           "Product Description",
           "Unit Price",
           "Quantity",
           "Amount");

    for(int i = 0; i < client.ProductCount; i++){

        printf("%-15s %-25s %-12.2f %-10d %-12.2f\n",

            client.PRODUCT[i].Prod_Code,
            client.PRODUCT[i].Prod_Description,
            client.PRODUCT[i].unitPrice,
            client.PRODUCT[i].quantity,
            client.PRODUCT[i].amount);
    }

    printf("\n");

    printf("\t\t\t\t\tTotal Billing : Php. %.2f\n",
           client.TotalBilling);

    return 0;

}

void Record(struct CUSTOMER *rec){

    int N = 0;

    printf("Enter Customer Name: ");
    fgets(rec->CustomerName, sizeof(rec->CustomerName), stdin);
    rec->CustomerName[strcspn(rec->CustomerName, "\n")] = '\0';

    printf("Enter Customer Address: ");
    fgets(rec->Cust_Address, sizeof(rec->Cust_Address), stdin);
    rec->Cust_Address[strcspn(rec->Cust_Address, "\n")] = '\0';

    printf("Enter Number of Orders: ");
    scanf("%d", &N);

    while(getchar() != '\n');

    if(N > 100){

        printf("Maximum orders is 100 only.\n");
        return;
    }

    rec->ProductCount = N;

    for(int i = 0; i < N; i++){

        printf("\tEnter Product Code: ");
        fgets(rec->PRODUCT[i].Prod_Code, sizeof(rec->PRODUCT[i].Prod_Code), stdin);
        if (strchr(rec->PRODUCT[i].Prod_Code, '\n') == NULL) {
        while (getchar() != '\n'); 
        }
        rec->PRODUCT[i].Prod_Code[strcspn(rec->PRODUCT[i].Prod_Code, "\n")] = '\0';

        printf("\tEnter Product Description: ");
        fgets(rec->PRODUCT[i].Prod_Description, sizeof(rec->PRODUCT[i].Prod_Description), stdin);
        rec->PRODUCT[i].Prod_Description[strcspn(rec->PRODUCT[i].Prod_Description, "\n")] = '\0';

        printf("\tEnter Unit Price: ");

        while(scanf("%f",
              &rec->PRODUCT[i].unitPrice) != 1){

            printf("Invalid input. Enter numbers only: ");

            while(getchar() != '\n');
        }

        printf("\tEnter number quantity: ");

        while(scanf("%d",
              &rec->PRODUCT[i].quantity) != 1){

            printf("Invalid quantity. Enter whole numbers only: ");

            while(getchar() != '\n');
        }

        while(getchar() != '\n');

        printf("\n");
    }
}

void KOMPUTE(struct CUSTOMER *rec){

    rec->TotalBilling = 0;

    for(int i = 0; i < rec->ProductCount; i++){

        rec->PRODUCT[i].amount = rec->PRODUCT[i].quantity * rec->PRODUCT[i].unitPrice;
        rec->TotalBilling += rec->PRODUCT[i].amount;
    }
}*/

#include <stdio.h>
#include <string.h>

struct CUSTOMER {

    char CustomerName[31];
    char Cust_Address[31];
    int ProductCount;
    float TotalBilling;

    struct PRODUCT{

        char Prod_Code[9];
        char Prod_Description[31];
        float unitPrice;
        int quantity;
        float amount;

    } PRODUCT[3];
};

void Record(struct CUSTOMER *rec);
void KOMPUTE(struct CUSTOMER *rec);

int main(){

    struct CUSTOMER client;

    printf("\t\t\tABC Hardware\n");

    Record(&client);
    KOMPUTE(&client);

    printf("\n\n");
    printf("\t\t\tABC HARDWARE COMPANY\n\n");

    printf("Receipt for Customer: %s\n", client.CustomerName);

    printf("Customer Address: %s\n", client.Cust_Address);

    printf("\n");

    printf("%-15s %-25s %-12s %-10s %-12s\n",
           "Product code",
           "Product Description",
           "Unit Price",
           "Quantity",
           "Amount");

    for(int i = 0; i < client.ProductCount; i++){

        printf("%-15s %-25s %-12.2f %-10d %-12.2f\n",

            client.PRODUCT[i].Prod_Code,
            client.PRODUCT[i].Prod_Description,
            client.PRODUCT[i].unitPrice,
            client.PRODUCT[i].quantity,
            client.PRODUCT[i].amount);
    }

    printf("\n");

    printf("\t\t\t\t\tTotal Billing : Php. %.2f\n", client.TotalBilling);

    return 0;
}

void Record(struct CUSTOMER *rec){

    rec->ProductCount = 3;

    printf("Enter Customer Name: ");
    fgets(rec->CustomerName, sizeof(rec->CustomerName), stdin);
    rec->CustomerName[strcspn(rec->CustomerName, "\n")] = '\0';

    printf("Enter Customer Address: ");
    fgets(rec->Cust_Address, sizeof(rec->Cust_Address), stdin);
    rec->Cust_Address[strcspn(rec->Cust_Address, "\n")] = '\0';

    for(int i = 0; i < 3; i++){

        printf("\tEnter Product Code: ");
        fgets(rec->PRODUCT[i].Prod_Code, sizeof(rec->PRODUCT[i].Prod_Code), stdin);
        if(strchr(rec->PRODUCT[i].Prod_Code, '\n') == NULL){
        while(getchar() != '\n');
        }
        rec->PRODUCT[i].Prod_Code[strcspn(rec->PRODUCT[i].Prod_Code, "\n")] = '\0';

        printf("\tEnter Product Description: ");
        fgets(rec->PRODUCT[i].Prod_Description, sizeof(rec->PRODUCT[i].Prod_Description), stdin);
        rec->PRODUCT[i].Prod_Description[strcspn(rec->PRODUCT[i].Prod_Description, "\n")] = '\0';

        printf("\tEnter Unit Price: ");
        while(scanf("%f", &rec->PRODUCT[i].unitPrice) != 1){
            printf("Invalid input. Enter numbers only: ");
            while(getchar() != '\n');
        }

        printf("\tEnter number quantity: ");

        while(scanf("%d", &rec->PRODUCT[i].quantity) != 1){
            printf("Invalid quantity. Enter whole numbers only: ");
            while(getchar() != '\n');
        }

        while(getchar() != '\n');

        printf("\n");
    }

}

void KOMPUTE(struct CUSTOMER *rec){

    rec->TotalBilling = 0;

    for(int i = 0; i < rec->ProductCount; i++){

        rec->PRODUCT[i].amount =
        rec->PRODUCT[i].quantity *
        rec->PRODUCT[i].unitPrice;

        rec->TotalBilling +=
        rec->PRODUCT[i].amount;
    }
}

