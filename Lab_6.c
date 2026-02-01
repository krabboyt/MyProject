
//работа с меню

#include "library.h"
#include <stdio.h>
#include <stdlib.h>

int main()
{
	struct Library lib = Create_Library();  //создаем пустую картотеку
	const char* file_name = "books.txt";    //имя файла для сохранения

	printf("\n\n___BOOK LIBRARY MANAGEMENT SYSTEM___\n\n");

	int choice;
	while (1)
	{
		printf("---MENU---\n");
		printf("1. Show all the books\n");
		printf("2. Add a new book\n");
		printf("3. Delete a book\n");
		printf("4. Save to the file '%s'\n", file_name);
		printf("5. Download from the file '%s'\n", file_name);
		printf("6. Sort the books\n");
        printf("7. Borrow a book\n");
        printf("8. Give a book back\n");
        printf("9. Show available books\n");
        printf("10. Show my borrowed books\n");
		printf("11. Exit\n");
		printf("Your choice: ");

		scanf_s("%d", &choice);

		if (choice < 1 || choice > 11) printf("Error! Enter a correct number.\n");

        while (getchar() != '\n');  //удаляет весь буфер до символа \n

        switch (choice) 
        {
        case 1:
            Print_Catalog(&lib);
            break;

        case 2:
            Add_Book(&lib);
            break;

        case 3:
            Delete_Book(&lib);
            break;

        case 4:
            Save_to_File(&lib, file_name);
            break;

        case 5:
            Load_from_File(&lib, file_name);
            break;

        case 6:

            if (lib.size == 0) 
            {
                printf("The library is empty! You should add some books.\n\n");
                break;
            }

            printf("\nChoose the field of the sorting:\n");
            printf("1. Name\n");
            printf("2. Author\n");
            printf("3. Year\n");
            printf("4. Price\n");
            printf("5. Category\n");
            printf("Your choice: ");

            int sort_choice;
            scanf_s("%d", &sort_choice);
            //getchar(); //очистить буфер

            switch (sort_choice) 
            {
            case 1: Sort_by_Name(&lib); break;
            case 2: Sort_by_Author(&lib); break;
            case 3: Sort_by_Year(&lib); break;
            case 4: Sort_by_Price(&lib); break;
            case 5: Sort_by_Category(&lib); break;
            default: printf("Incorrect choice!\n\n"); break;
            }

            //Print_Catalog(&lib);   //показать результат сортировки
            break;

        case 7:
            Borrow_Book(&lib);
            break;

        case 8:
            Return_Book(&lib);
            break;

        case 9:
            Show_Available_Books(&lib);
            break;

        case 10:
            Show_Books_by_Borrower(&lib);
            break;

        case 11:
            
            free(lib.books);    //освободить память перед выходом
            printf("Good bye! See you soon!!\n");
            return 0;

        default:
            printf("Error! Enter the number from 1 to 11.\n\n");
        }
    }
    return 0;
}












	