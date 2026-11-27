#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

struct Date
{
	int month;
	int day;
	int year;
};

struct library_borrowing
{
	char borrowername[50];
	char isbn[20];
	char booktitle[50];
	char bookauthor[50];
	int fine;
	int totaldays;
	struct Date date_borrowed;
	struct Date date_returned; 
};

	int main ()
{	
	int N;

	printf("LIBRARY BORROWING\n\n");
	printf("Enter number of students: ");
	scanf("%d", &N);
	getchar();
	
	struct library_borrowing *borrowers;
    borrowers = (struct library_borrowing*) malloc(N * sizeof *borrowers);	
    
    if (borrowers == NULL) {
    printf("Memory allocation failed\n");
    return 1;
}
	
	for(int i = 0; i < N; i++)
	{
		printf("\nEnter name of borrower: ");
		fgets(borrowers[i].borrowername, 50, stdin);
		borrowers[i].borrowername[strcspn(borrowers[i].borrowername, "\n")] = '\0';
		
		char isbn_input[100];

while (1) {
    printf("Enter ISBN (XXX-X-XXX-XXXXX-X): ");
    fgets(isbn_input, sizeof(isbn_input), stdin);

    isbn_input[strcspn(isbn_input, "\n")] = '\0';

    if (strlen(isbn_input) == 17 &&
        isbn_input[3] == '-' &&
        isbn_input[5] == '-' &&
        isbn_input[9] == '-' &&
        isbn_input[15] == '-') 
    {
        int valid = 1;

        for (int i = 0; i < strlen(isbn_input); i++) {
            if (i == 3 || i == 5 || i == 9 || i == 15)
                continue;

            if (isbn_input[i] < '0' || isbn_input[i] > '9') {
                valid = 0;
                break;
            }
        }

        if (valid) {
            strcpy(borrowers[i].isbn, isbn_input);
            break;
        }
    }
    printf("Invalid ISBN format. Try again.\n");
}

		printf("Enter Book Title: ");	
		fgets(borrowers[i].booktitle, 50, stdin);
		borrowers[i].booktitle[strcspn(borrowers[i].booktitle, "\n")] = '\0';

		printf("Enter Book Author: ");
		fgets(borrowers[i].bookauthor, 50, stdin);
		borrowers[i].bookauthor[strcspn(borrowers[i].bookauthor, "\n")] = '\0';
		
		char input[100];
		int y, m, d;

		while (1) {
    	printf("Enter Borrow Date (YYYY-MM-DD): ");
    	fgets(input, sizeof(input), stdin);

    	if (sscanf(input, "%d-%d-%d", &y, &m, &d) == 3 &&
        input[4] == '-' && input[7] == '-' &&
        m >= 1 && m <= 12 &&
        d >= 1 && d <= 31)
    	{
        borrowers[i].date_borrowed.year = y;
        borrowers[i].date_borrowed.month = m;
        borrowers[i].date_borrowed.day = d;
        break;
    	}

    	printf("Invalid format. Use YYYY-MM-DD only.\n");
		}
			
		while (1) {
    	printf("Enter Returned Date (YYYY-MM-DD): ");
    	fgets(input, sizeof(input), stdin);

    	if (sscanf(input, "%d-%d-%d", &y, &m, &d) == 3 &&
        input[4] == '-' && input[7] == '-' &&
        m >= 1 && m <= 12 &&
        d >= 1 && d <= 31)
    	{
        borrowers[i].date_returned.year = y;
        borrowers[i].date_returned.month = m;
        borrowers[i].date_returned.day = d;
        break;
    	}

    	printf("Invalid format. Use YYYY-MM-DD only.\n");
		}
		
		struct tm borrow = {0}, ret = {0};

		borrow.tm_year = borrowers[i].date_borrowed.year - 1900;
		borrow.tm_mon  = borrowers[i].date_borrowed.month - 1;
		borrow.tm_mday = borrowers[i].date_borrowed.day;

		ret.tm_year = borrowers[i].date_returned.year - 1900;
		ret.tm_mon  = borrowers[i].date_returned.month - 1;
		ret.tm_mday = borrowers[i].date_returned.day;

		borrowers[i].totaldays = difftime(mktime(&ret), mktime(&borrow)) / 86400;

		borrowers[i].fine = (borrowers[i].totaldays > 7) ? (borrowers[i].totaldays - 7) * 10 : 0;
	}
	
	printf("\n\nABC LIBRARY WEEKLY REPORT\n\n");
	
	for(int i = 0; i < N; i++)
	{
		printf("\nName of Borrower: %s\n", borrowers[i].borrowername);
		printf("ISBN: %s\n", borrowers[i].isbn);
		printf("Book Title: %s\n", borrowers[i].booktitle);
		printf("Book Author(s): %s\n", borrowers[i].bookauthor);
		printf("Date Borrowed: %d-%d-%d\n",
    		borrowers[i].date_borrowed.year,
    		borrowers[i].date_borrowed.month,
    		borrowers[i].date_borrowed.day);
		printf("Date Returned: %d-%d-%d\n",
    		borrowers[i].date_returned.year,
    		borrowers[i].date_returned.month,
    		borrowers[i].date_returned.day);
		printf("Days kept: %d\n", borrowers[i].totaldays);
		printf("FINE: %d pesos\n", borrowers[i].fine);
	}
	
	free(borrowers);
	
	return 0;	
}