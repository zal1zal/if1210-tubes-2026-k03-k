#ifndef SEARCH_H
#define SEARCH_H

#include <stdio.h>

#include "../header/boolean.h"
#include "../header/database.h"
#include "../header/warna.h"

/*
I.S. : c karakter sembarang
F.S. : Mengembalikan c dalam huruf kecil jika berupa huruf besar, atau c jika bukan
*/
char toLowerChar(char c);

/*
I.S. : source dan query terdefinisi
F.S. : Mengembalikan true jika query merupakan substring dari source (case-insensitive)
*/
boolean isSubstring(char *source, char *query);

/*
I.S. : W terdefinisi
F.S. : Elemen-elemen W terurut membesar (ascending) berdasarkan URL-nya
*/
void bubbleSortURL(WebDatabase *W);

/*
I.S. : W terdefinisi dan sudah terurut berdasarkan URL, query terdefinisi
F.S. : Mengembalikan indeks halaman di W yang URL-nya cocok dengan query menggunakan Binary Search
*/
int  binarySearchURL(WebDatabase *W, char *query);

/*
I.S. : W terdefinisi, query terdefinisi
F.S. : Menampilkan seluruh halaman di W yang mengandung query di URL-nya
*/
void search(WebDatabase W, char *query);

#endif