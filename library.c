
//работа с книгами

#include "library.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>


//создаЄм пустую картотеку
struct Library Create_Library()
{
	struct Library lib;
	lib.books = NULL;  //пока нет массива из кинг
	lib.size = 0;  //нет книг
	lib.cap = 0;   //нет места

	return lib;
}


//--ƒќЅј¬Ћя≈ћ Ќќ¬”ё  Ќ»√” ¬  ј–“ќ“≈ ”--


void Add_Book(struct Library* lib)
{
	//если места не хватает, то мы увеличим массив
	if ((*lib).size >= lib->cap)
	{
		//нова€ Ємкость: если пусто - 2 места, иначе в 2 раза больше
		int new_cap = (lib->cap == 0) ? 2 : lib->cap * 2;

		//выдел€ем новую пам€ть
		struct BOOK* new_books = (struct BOOK*)realloc(lib->books, new_cap * sizeof(struct BOOK));

		//провер€ем, получилось ли выделить пам€ть
		if (new_books == NULL)
		{
			printf("Error! Not enough memory.\n");
			return;
		}

		lib->books = new_books;  //обновл€ем указатель на массив книг
		lib->cap = new_cap;  //обновл€ем вместимость
	}

	//ввод данных книги

	printf("\n --- Adding a new book ---\n");

	printf("Name: ");
	fgets(lib->books[lib->size].name, MAX_STR_LEN, stdin);   //вводим название с клавиатуры (с пробелами)
	lib->books[lib->size].name[strcspn(lib->books[lib->size].name, "\n")] = '\0';  //убираем символ \n в конце строки

	printf("Author: ");  //всЄ то же самое, но дл€ автора
	fgets(lib->books[lib->size].author, MAX_STR_LEN, stdin);
	lib->books[lib->size].author[strcspn(lib->books[lib->size].author, "\n")] = '\0';  //убираем символ \n в конце строки

	printf("Year: ");
	scanf_s("%d", &(lib->books[lib->size].year));
	while (getchar() != '\n');  //очищаем буфер после scanf

	printf("Price: ");
	scanf_s("%lf", &(lib->books[lib->size].price));
	while (getchar() != '\n');  //очищаем буфер после scanf

	printf("Category: ");  
	fgets(lib->books[lib->size].category, MAX_STR_LEN, stdin);
	lib->books[lib->size].category[strcspn(lib->books[lib->size].category, "\n")] = '\0'; 

	lib->size++;  //увеличиваем количество книг
	printf("The book is added.\n\n");
}



//--”ƒјЋя≈ћ  Ќ»√” »«  ј–“ќ“≈ » ѕќ Ќќћ≈–”--


void Delete_Book(struct Library* lib)
{
	if (lib->size == 0)
	{
		printf("The library is empty.\n\n");
		return;
	}

	Print_Catalog(lib);

	printf("Enter the number of the book you want to delete (1 - %d): ", lib->size);
	int num;
	scanf_s("%d", &num);
	//getchar();

	//проверим, что номер в правильном диапазоне
	if (num < 1 || num > lib->size)
	{
		printf("Error! Incorrent number.\n\n");
		return;
	}

	//переводим номер в индекс массива (нумераци€ с 0)
	int index = num - 1;

	//сдвигаем все книги после удал€емой влево (копируем)
	for (int i = index; i < lib->size - 1; i++)
	{
		lib->books[i] = lib->books[i + 1];
	}

	lib->size--;  //уменьшаем количество книг
	printf("The book is deleted.\n\n");
}


//--¬џ¬ќƒ»ћ —ѕ»—ќ   Ќ»√--

void Print_Catalog(struct Library* lib)
{
	if (lib->size == 0)
	{
		printf("The library is empty.\n\n");
		return;
	}

	printf ("\n--The list of books (%d pieces)--\n", lib->size);
	for (int i = 0; i < lib->size; i++)
	{
		printf("%2d. %-25s | %-20s | %4d year | %6.2f rubles | %s\n",
			i+1, 
			lib->books[i].name,
			lib->books[i].author,
			lib->books[i].year,
			lib->books[i].price,
			lib->books[i].category);
	}
	printf("-------------------------------------\n\n");
}


//--—ќ’–јЌя≈ћ  ј–“ќ“≈ ” ¬ ‘ј…Ћ--

void Save_to_File(struct Library* lib, const char* file_name)
{
	if (lib->size == 0) printf("The library is empty.\n\n");

	FILE* file = fopen(file_name, "w");

	if (file == NULL)
	{
		printf("Error!\n");
		return;
	}

	//записываем каждую книгу

	for (int i = 0; i < lib->size; i++)
	{
		fprintf(file, "%s | %s | %d | %.2f | %s\n",
			lib->books[i].name,
			lib->books[i].author,
			lib->books[i].year,
			lib->books[i].price,
			lib->books[i].category);
	}

	fclose(file);
	printf("The list is saved on the file.\n");
}


//--«ј√–”∆ј≈ћ  ј–“ќ“≈ ” »« ‘ј…Ћј--

void Load_from_File(struct Library* lib, const char* file_name)
{
	FILE* file = fopen(file_name, "r");

	if (file == NULL)
	{
		printf("Error!\n");
		return;
	}

	lib->size = 0; //очищаем текущую картотеку

	char line[256];

	//читаем файл построчно
	while (fgets(line, sizeof(line), file))  //читает одну строку текста из файла и сохран€ет еЄ в массив символов (строку).
	{
		//уберем символ перевода строки
		line[strcspn(line, "\n")] = '\0';

		//пропустим пустые строки
		if (strlen(line) == 0) continue;  //считает количество символов в строке до первого \0

		//разобьЄм строку на части по символу |
		char* parts[5];  //массив дл€ хранени€ частей
		char* token = strtok(line, "|");  //strtok делит строку на части, token - указатель на начало части
		int count = 0;

		while (token != NULL && count < 5)
		{
			parts[count] = token;
			token = strtok(NULL, "|");   //функци€ запоминает, где остановилась в прошлый раз, и продолжает поиск оттуда; замен€ет | на \0
			count++;
		}

		//проверим, что получили все 5 частей
		if (count != 5)
		{
			printf("Error! Your line is incorrect.");
			return;
		}

		//если места не хватает
		if (lib->size >= lib->cap)
		{
			int new_cap = (lib->cap == 0) ? 2 : lib->cap * 2;
			struct BOOK* new_books = (struct BOOK*)realloc(lib->books, new_cap * sizeof(struct BOOK));
			if (new_books == NULL)
			{
				printf("Memory error!");
				fclose(file);
			}
			lib->books = new_books;
			lib->cap = new_cap;
		}

		//скопируем данные в структуру книги

		strncpy(lib->books[lib->size].name, parts[0], MAX_STR_LEN);   //strncpy(куда_копировать, откуда_копировать, максимум_символов);
		lib->books[lib->size].name[MAX_STR_LEN - 1] = '\0';

		strncpy(lib->books[lib->size].author, parts[1], MAX_STR_LEN);   
		lib->books[lib->size].author[MAX_STR_LEN - 1] = '\0';

		lib->books[lib->size].year = atoi(parts[2]);   //ASCII to integer

		lib->books[lib->size].price = atoi(parts[3]);   //ASCII to float

		strncpy(lib->books[lib->size].category, parts[4], MAX_STR_LEN);
		lib->books[lib->size].category[MAX_STR_LEN - 1] = '\0';

		lib->size++;
	}

	fclose(file);
	printf("%d books were downloaded from the file '%s'\n\n", lib->size, file_name);
}


//--¬—ѕќћќ√ј“≈Ћ№Ќјя ‘”Ќ ÷»я (сравниваем две строки)--

int Str_Compare(const char* s1, const char* s2)
{
	while (*s1 && *s2)  //*s1 - символ, на который указывает s1
	{
		char c1 = tolower(*s1);  //tolower делает букву строчной (¬ = в)
		char c2 = tolower(*s2);
		if (c1 != c2) return c1 - c2;
		s1++;
		s2++;
	}
	return tolower(*s1) - tolower(*s2);   //кака€-то из строк закончилась раньше другой
}



//--—ќ–“»–ќ¬ ј ѕќ Ќј«¬јЌ»ё (пузырькова€ сортировка)--

void Sort_by_Name(struct Library* lib)
{
	if (lib->size <= 1)
	{
		printf("There is nothing to sort!");
		return;
	}
		
	for (int i = 0; i < lib->size - 1; i++)  //сколько раз проходим по всему списку
	{
		for (int j = 0; j < lib->size - i - 1; j++)   //по соседним парам книг
		{
			if (Str_Compare(lib->books[j].name, lib->books[j + 1].name) > 0)
			{
				struct BOOK temp = lib->books[j];
				lib->books[j] = lib->books[j + 1];
				lib->books[j + 1] = temp;
			}
		}
	}
	Show_Sorted_Result(lib, "name");
}

//--—ќ–“»–ќ¬ ј ѕќ ј¬“ќ–”--

void Sort_by_Author(struct Library* lib)
{
	if (lib->size <= 1)
	{
		printf("There is nothing to sort!");
		return;
	}

	for (int i = 0; i < lib->size - 1; i++)  //сколько раз проходим по всему списку
	{
		for (int j = 0; j < lib->size - i - 1; j++)   //по соседним парам книг
		{
			if (Str_Compare(lib->books[j].author, lib->books[j + 1].author) > 0)
			{
				struct BOOK temp = lib->books[j];
				lib->books[j] = lib->books[j + 1];
				lib->books[j + 1] = temp;
			}
		}
	}
	Show_Sorted_Result(lib, "author");
}


//--—ќ–“»–ќ¬ ј ѕќ √ќƒ”--

void Sort_by_Year(struct Library* lib) 
{
	if (lib->size <= 1)
	{
		printf("There is nothing to sort!");
		return;
	}

	for (int i = 0; i < lib->size - 1; i++) {
		for (int j = 0; j < lib->size - i - 1; j++) {
			if (lib->books[j].year > lib->books[j + 1].year) {
				struct BOOK temp = lib->books[j];
				lib->books[j] = lib->books[j + 1];
				lib->books[j + 1] = temp;
			}
		}
	}
	Show_Sorted_Result(lib, "year");
}


//--—ќ–“»–ќ¬ ј ѕќ ÷≈Ќ≈--

void Sort_by_Price(struct Library* lib)
{
	if (lib->size <= 1)
	{
		printf("There is nothing to sort!");
		return;
	}

	for (int i = 0; i < lib->size - 1; i++) {
		for (int j = 0; j < lib->size - i - 1; j++) {
			if (lib->books[j].price > lib->books[j + 1].price) {
				struct BOOK temp = lib->books[j];
				lib->books[j] = lib->books[j + 1];
				lib->books[j + 1] = temp;
			}
		}
	}
	Show_Sorted_Result(lib, "price");
}


//--—ќ–“»–ќ¬ ј ѕќ  ј“≈√ќ–»»--

void Sort_by_Category(struct Library* lib)
{
	if (lib->size <= 1)
	{
		printf("There is nothing to sort!");
		return;
	}

	for (int i = 0; i < lib->size - 1; i++)  
	{
		for (int j = 0; j < lib->size - i - 1; j++)   
		{
			if (Str_Compare(lib->books[j].category, lib->books[j + 1].category) > 0)
			{
				struct BOOK temp = lib->books[j];
				lib->books[j] = lib->books[j + 1];
				lib->books[j + 1] = temp;
			}
		}
	}
	Show_Sorted_Result(lib, "category");
}



//--¬—ѕќћќ√ј“≈Ћ№Ќјя ‘”Ќ ÷»я (вывод сортировки)--

void Show_Sorted_Result(struct Library* lib, const char* field_name)
{
	printf("\n Sorting by field \"%s\" has been completed!\n", field_name);
	printf("Result:\n");
	Print_Catalog(lib);  //используем уже существующую функцию печати
}


//--ѕќ ј«ј“№ ƒќ—“”ѕЌџ≈  Ќ»√»--

int Show_Available_Books(struct Library* lib)
{
	if (lib->size == 0)
	{
		printf("The library is empty.\n\n");
		return;
	}

	int count = 0;
	printf("\n--Available_Books--\n");

	for (int i = 0; i < lib->size; i++) 
	{
		if (lib->books[i].borrower[0] == '\0')   //книгу никто не брал
		{
			printf("%2d. %-25s | %-20s | %4d year | %6.2f rubles | %12s\n",
				count + 1,
				lib->books[i].name,
				lib->books[i].author,
				lib->books[i].year,
				lib->books[i].price,
				lib->books[i].category);
			count++;
		}
	}
	if (count == 0)
	{
		printf("No books are available!\n");
		return;
	}
	else printf("%d of books are available.\n", count);
	
	return count;
}

//--¬«я“№  Ќ»√”--

void Borrow_Book(struct Library* lib) 
{
	if (lib->size == 0)
	{
		printf("The library is empty.\n\n");
		return;
	}

	int count = Show_Available_Books(&lib);

	if (count == 0)
	{
		printf("No books are available!\n");
		return;
	}

	printf ("Enter the number of the book you want to borrow (1-%d): ", count);
	int choice;
	scanf_s("%d", &choice);
	while (getchar() != '\n');

	if (choice < 1 || choice > count)
	{
		printf("Error! Incorrect number.\n\n");
		return;
	}
	
	int real_index = -1;   //находим реальный индекс книги в массиве
	int counter = 0;
	for (int i = 0; i < lib->size; i++) 
	{
		if (lib->books[i].borrower[0] == '\0') //книга не зан€та
		{
			counter++;
			if (counter == choice) 
			{
				real_index = i;
				break;
			}
		}
	}

	if (real_index == -1)
	{
		printf("Error! The book is not found.\n\n");
		return;
	}

	printf("Enter your name: ");   //вводим им€ заЄмщика
	fgets(lib->books[real_index].borrower, MAX_STR_LEN, stdin);
	lib->books[real_index].borrower[strcspn(lib->books[real_index].borrower, "\n")] = '\0';

	if (strlen(lib->books[real_index].borrower) == 0) 
	{
		printf("Error! try again.\n\n");
		lib->books[real_index].borrower[0] = '\0'; //вернуть книгу в доступные
		return;
	}

	printf("You have borrowed a book number %d!\n\n",lib->books[real_index].name);
}

//--ѕќ ј«ј“№  Ќ»√», ¬«я“џ≈ „»“ј“≈Ћ≈ћ--

int Show_Books_by_Borrower(struct Library* lib)
{
	if (lib->size == 0)
	{
		printf("The library is empty.\n\n");
		return;
	}

	printf("Enter your name: ");
	char name[MAX_STR_LEN];
	fgets(name, MAX_STR_LEN, stdin);
	name[strcspn(name, "\n")] = '\0';

	if (strlen(name) == 0)
	{
		printf("Error! Enter your name again.\n\n");
		return;
	}
	
	int count = 0;
	printf("\n--Your books!--\n");

	for (int i = 0; i < lib->size; i++) 
	{
		if (strcmp(lib->books[i].borrower, name) == 0)   //если строки совпадают
		{
			printf("%2d. %-25s | %-20s | %4d year | %6.2f rubles\n",
				count + 1,
				lib->books[i].name,
				lib->books[i].author,
				lib->books[i].year,
				lib->books[i].price);
			count++;
		}
	}

	if (count == 0) printf("You have no books now..\n");
	else printf("You have %s books now.\n", count);
	
	printf("--------------------------------------\n\n");

	return count;
}

//--¬≈–Ќ”“№  Ќ»√”--

void Return_Book(struct Library* lib)
{
	if (lib->size == 0) printf("The library is empty.\n\n");

	int borrowed_count = Show_Books_by_Borrower(&lib);

	if (borrowed_count == 0)
	{
		printf("You have no books now..\n");
		return;
	}

	printf ("Enter the number of the book you want to give back (1-%d): ", borrowed_count);

	int choice;
	scanf_s("%d", &choice);
	while (getchar() != '\n');

	if (choice < 1 || choice > borrowed_count)
	{
		printf("Error! Incorrect number.\n\n");
		return;
	}

	int real_index = -1;   //находим реальный индекс книги в массиве
	int counter = 0;
	for (int i = 0; i < lib->size; i++) 
	{
		if (lib->books[i].borrower[0] != '\0') 
		{
			counter++;
			if (counter == choice) 
			{
				real_index = i;
				break;
			}
		}
	}

	if (real_index == -1)
	{
		printf("Error! The book is not found.\n\n");
		return;
	}
	
	lib->books[real_index].borrower[0] = '\0';  //очищаем им€ заЄмщика (книга становитс€ доступной)

	printf("The book is given back!\n\n");	
}


































































































































