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
	char isbn[14];
	char booktitle[50];
	char bookauthor[50];
	int fine;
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
		
		printf("Enter ISBN: ");
		fgets(borrowers[i].isbn, 14, stdin);
		borrowers[i].isbn[strcspn(borrowers[i].isbn, "\n")] = '\0';

		printf("Enter Book Title: ");	
		fgets(borrowers[i].booktitle, 50, stdin);
		borrowers[i].booktitle[strcspn(borrowers[i].booktitle, "\n")] = '\0';

		printf("Enter Book Author: ");
		fgets(borrowers[i].bookauthor, 50, stdin);
		borrowers[i].bookauthor[strcspn(borrowers[i].bookauthor, "\n")] = '\0';
		
		printf("Enter Borrow Date (YYYY-MM-DD): ");
		scanf("%d-%d-%d", 
			&borrowers[i].date_borrowed.year, 
			&borrowers[i].date_borrowed.month, 
			&borrowers[i].date_borrowed.day);
		getchar();
			
		printf("Enter Returned Date (YYYY-MM-DD): ");
		scanf("%d-%d-%d",
			&borrowers[i].date_returned.year,
			&borrowers[i].date_returned.month,
			&borrowers[i].date_returned.day);
		getchar();
		
		struct tm borrow = {0}, ret = {0};

		borrow.tm_year = borrowers[i].date_borrowed.year - 1900;
		borrow.tm_mon  = borrowers[i].date_borrowed.month - 1;
		borrow.tm_mday = borrowers[i].date_borrowed.day;

		ret.tm_year = borrowers[i].date_returned.year - 1900;
		ret.tm_mon  = borrowers[i].date_returned.month - 1;
		ret.tm_mday = borrowers[i].date_returned.day;

		int totaldays = difftime(mktime(&ret), mktime(&borrow)) / 86400;

		borrowers[i].fine = (totaldays > 7) ? (totaldays - 7) * 10 : 0;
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
		printf("FINE: %d pesos\n", borrowers[i].fine);
	}
	
	free(borrowers);
	
	return 0;	
}
