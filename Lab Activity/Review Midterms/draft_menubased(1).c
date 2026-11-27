


#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>


struct date{
    int month;
    int day;
    int year;
};


struct time{
    int hours;
    int minutes;
};


struct customer{
    char name[50];
};


struct item{
    char name_ofitem[50];
    float price;
    int quantity;
    float total_price;
};


struct classification{
    char discount_type[99];
    float discounted_price;
};


struct receipt {
    int receiptid;
    struct date dates;
    struct time times;
    struct customer c;
    struct item orders[10];


    float subtotal;
    float tax;
    float total_amount;


    char mode_payment[20];
    struct classification discount;
};


void display_welcome();
int display_menu();
void show_food_menu(struct item menu[]);
void place_order(struct receipt *r, struct item menu[], int *count);
void view_order(struct receipt r, int count);
void checkout(struct receipt *r, int count);


int main()
{
    time_t t;
    time(&t);


    struct tm *current = localtime(&t);


    srand(time(0));


    struct receipt r;


    r.receiptid = rand() % 9000 + 1000;


    r.dates.month = current->tm_mon + 1;
    r.dates.day = current->tm_mday;
    r.dates.year = current->tm_year + 1900;


    r.times.hours = current->tm_hour;
    r.times.minutes = current->tm_min;


    r.subtotal = 0;


    struct item menu[24] = {


        {"Burger Steak with Rice", 120.00},
        {"Fried Chicken with Rice", 145.00},
        {"Spaghetti", 95.00},
        {"Cheeseburger", 110.00},
        {"Pizza Slice", 85.00},
        {"Carbonara Pasta", 130.00},
        {"Chicken Sandwich", 105.00},
        {"French Fries", 75.00},


        {"Iced Tea", 45.00},
        {"Lemonade", 50.00},
        {"Orange Juice", 60.00},
        {"Soft Drinks", 35.00},
        {"Milk Tea", 90.00},
        {"Fruit Shake", 95.00},
        {"Iced Coffee", 75.00},
        {"Hot Coffee", 55.00},


        {"Halo-Halo", 75.00},
        {"Banana Con Yelo", 75.00},
        {"Ice Cream Sundae", 60.00},
        {"Leche Flan", 80.00},
        {"Puto Bumbong", 70.00},
        {"Brownies", 45.00},
        {"Cookies", 30.00},
        {"Donuts", 35.00}
    };


    int count = 0;
    int choice;


    display_welcome();


    system("cls");


    printf("Enter Customer Name: ");
    fgets(r.c.name, sizeof(r.c.name), stdin);


    r.c.name[strcspn(r.c.name, "\n")] = '\0';


    while(1){


        choice = display_menu();


        switch(choice){


            case 1:
                place_order(&r, menu, &count);
                break;


            case 2:
                view_order(r, count);
                break;


            case 3:
                checkout(&r, count);
                return 0;


            default:
                printf("\nInvalid choice!\n");
        }
    }


    return 0;
}


void display_welcome(){


    printf("==============================================================\n");
    printf("||                                                          ||\n");
    printf("||        +----------------------------------------+        ||\n");
    printf("||        |                                        |        ||\n");
    printf("||        |         CARONMIC'S RESTAURANT          |        ||\n");
    printf("||        |                                        |        ||\n");
    printf("||        +----------------------------------------+        ||\n");
    printf("||                                                          ||\n");
    printf("==============================================================\n");
    printf("||                                                          ||\n");
    printf("||                      W E L C O M E !                     ||\n");
    printf("||                                                          ||\n");
    printf("==============================================================\n");


    printf("\n\n\t\t[Press Enter to Initiate]\n\t\t\t   ");
    getchar();
}


int display_menu(){


    int choice_menu;


    printf("\n===============================================================\n");
    printf("\t\t   CARONMIC'S RESTAURANT\n");
    printf("===============================================================\n");


    printf("[1] Place an Order\n");
    printf("[2] View my Order\n");
    printf("[3] Checkout\n\n");


    printf("Enter Choice: ");
    scanf("%d", &choice_menu);
   
    system("cls");


    return choice_menu;
}


void show_food_menu(struct item menu[]){


    printf("\n                          CARONMIC'S RESTAURANT\n");
    printf("---------------------------------------------------------------------\n");
    printf("|Item No. | Caronmic's Specialties             | Initial Price |\n");
    printf("---------------------------------------------------------------------\n");


    printf("|============================== MEALS ===============================|\n\n");


    for(int i = 0; i < 8; i++) {


        printf("| %-8d | %-23s | P%-28.2f |\n",
               i + 1,
               menu[i].name_ofitem,
               menu[i].price);
    }


    printf("\n|============================= DRINKS ===============================|\n\n");


    for(int i = 8; i < 16; i++) {


        printf("| %-8d | %-23s | P%-28.2f |\n",
               i + 1,
               menu[i].name_ofitem,
               menu[i].price);
    }


    printf("\n|============================ DESSERTS ==============================|\n\n");


    for(int i = 16; i < 24; i++) {


        printf("| %-8d | %-23s | P%-28.2f |\n",
               i + 1,
               menu[i].name_ofitem,
               menu[i].price);
    }


    printf("\n=====================================================================\n");
}


void place_order(struct receipt *r, struct item menu[], int *count){


    int choice, quantity;
    char addMore;
   
    show_food_menu(menu);


    do{


        if(*count >= 10){


            printf("\nMaximum order limit reached!\n");
            return;
        }


        printf("\nEnter Item Number: ");
        scanf("%d", &choice);


        if(choice < 1 || choice > 24){


            printf("Invalid item number!\n");
            continue;
        }


        printf("Enter Quantity: ");
        scanf("%d", &quantity);


        if(quantity <= 0){


            printf("\nInvalid quantity!\n");
            printf("\nEnter Quantity: ");
            scanf("%d", &quantity);
        }


        strcpy(r->orders[*count].name_ofitem,
               menu[choice - 1].name_ofitem);


        r->orders[*count].price = menu[choice - 1].price;


        r->orders[*count].quantity = quantity;


        r->orders[*count].total_price =
            r->orders[*count].price * quantity;


        r->subtotal += r->orders[*count].total_price;


        (*count)++;


        printf("\nItem added successfully!\n");


        printf("Add another order? (Y/N): ");
        scanf(" %c", &addMore);


    }while(addMore == 'Y' || addMore == 'y');
   
    system ("cls");
}


void view_order(struct receipt r, int count){
   
    system("cls");


    if(count == 0){


        printf("\nNo current orders.\n");
        return;
    }


    printf("\n================ CURRENT ORDER ====================\n");


    printf("%-25s %-8s %-10s\n",
           "Item",
           "Qty",
           "Total");


    printf("---------------------------------------------------\n");


    for(int i = 0; i < count; i++){


        printf("%-25s %-8d P%-10.2f\n",
               r.orders[i].name_ofitem,
               r.orders[i].quantity,
               r.orders[i].total_price);
    }


    printf("---------------------------------------------------\n");


    printf("Subtotal: P%.2f\n", r.subtotal);
   
    printf("\n\n[Press Enter to Back]: ");
    getchar();
    getchar();
   
    system("cls");
}


void checkout(struct receipt *r, int count){
   
    system("cls");


    if(count == 0){


        printf("\nCannot checkout with empty orders!\n");
        return;
    }


    int discountChoice;
    float discountAmount = 0;


    r->tax = r->subtotal * 12 / 112;


    printf("\nSelect Discount Type\n");
    printf("[1] PWD Discount(20%%)\n");
    printf("[2] Student Discount (10%%)\n");
    printf("[3] Senior Citizen Discount (20%%)\n");
    printf("[4] No Discount\n");


    printf("Enter choice: ");
    scanf("%d", &discountChoice);


    switch(discountChoice){


        case 1:
            strcpy(r->discount.discount_type, "PWD Discount");
            discountAmount = r->subtotal * 0.20;
            break;


        case 2:
            strcpy(r->discount.discount_type, "Student Discount");
            discountAmount = r->subtotal * 0.10;
            break;


        case 3:
            strcpy(r->discount.discount_type, "Senior Citizen Discount");
            discountAmount = r->subtotal * 0.20;
            break;


        default:
            strcpy(r->discount.discount_type, "No Discount");
            discountAmount = 0;
    }


    r->discount.discounted_price = discountAmount;


    r->total_amount =
        r->subtotal - discountAmount;


    printf("\nEnter Payment Method (Cash/GCash/Card): ");
    scanf("%s", r->mode_payment);
   
    system("cls");


    printf("\n\n===================== RECEIPT =====================\n");


    printf("Receipt No: %d\n", r->receiptid);


    printf("Date: %02d/%02d/%d\n",
           r->dates.month,
           r->dates.day,
           r->dates.year);


    printf("Time: %02d:%02d\n",
           r->times.hours,
           r->times.minutes);


    printf("Customer Name: %s\n", r->c.name);


    printf("\n---------------------------------------------------\n");


    printf("%-25s %-8s %-10s\n",
           "Item",
           "Qty",
           "Total");


    printf("---------------------------------------------------\n");


    for(int i = 0; i < count; i++){


        printf("%-25s %-8d P%-10.2f\n",
               r->orders[i].name_ofitem,
               r->orders[i].quantity,
               r->orders[i].total_price);
    }


    printf("---------------------------------------------------\n");


    printf("Subtotal:                          P%.2f\n", r->subtotal);
    printf("VAT Included:                      P%.2f\n", r->tax);


    printf("Discount:                        - P%.2f\n",
           r->discount.discounted_price);


    printf("\nTotal Amount:                      P%.2f\n\n",
           r->total_amount);


    printf("Discount Type: %s\n",
           r->discount.discount_type);


    printf("Payment Method: %s\n",
           r->mode_payment);


    printf("\nThank you for dining at Caronmic's Restaurant!\n");
}

