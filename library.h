
//объ€вление функций и структур

#define _CRT_SECURE_NO_WARNINGS

#pragma once

#define MAX_STR_LEN 100 //максимальна€ длина строки

struct BOOK   //структура дл€ хранени€ одной книги
{
	char author [MAX_STR_LEN];
	char name[MAX_STR_LEN];
	int year;
	double price;
	char category[MAX_STR_LEN];
	char borrower[MAX_STR_LEN];
};

struct Library   //структура дл€ хранени€ всй картотеки
{
	struct BOOK* books;  //динамический массив книг
	int size;   //текущее кол-во книг
	int cap; // capacity, вместимость массива
};


//прототипы функций

struct Library Create_Library();  //создать пустую картотеку

void Add_Book(struct Library* lib);  //добавить новую книгу
//lib - указатель на структуру, т.е. работаем с оригиналом, а не с копией

void Delete_Book(struct Library* lib); //удаление книги по номеру

void Print_Catalog(struct Library* lib); //вывести список всех книг из картотеки

void Save_to_File(struct Library* lib, const char* file_name); //сохранить картотеку в файл

void Load_from_File(struct Library* lib, const char* file_name); //загрузить картотеку из файла

void Sort_by_Name(struct Library* lib);  //сортировка книг по названию (от ј до я)

void Sort_by_Author(struct Library* lib);  //сортировка книг по автору (от ј до я)

void Sort_by_Year(struct Library* lib);  //сортировка книг по году (от старых к новым)

void Sort_by_Price(struct Library* lib);  //сортировка книг по цене (от дешЄвых к дорогим)

void Sort_by_Category(struct Library* lib);  //сортировка книг по жанру (от ј до я)

void Show_Sorted_Result(struct Library* lib, const char* field_name);  //показать результат сортировки с заголовком

void Borrow_Book(struct Library* lib);  //вз€ть книгу почитать

void Return_Book(struct Library* lib);  //вернуть книгу в библиотеку

int Show_Available_Books(struct Library* lib);  //показать только доступные книги

int Show_Books_by_Borrower(struct Library* lib);  //показать книги по имени заЄмщика

