#ifndef TRACK_H
#define TRACK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//Структура описывающая один трек

typedef struct {
	int id;//уникальный номер  ID
	char title[100];//название трека
	char artist[100];//исполнитель
	char genre[50];//жанр
	int year;//год выпуска
	int duration;//длительность в секундах
} Track;

//Структура для динамической базы данных
typedef struct {
	Track* data;//Указатель на массив треков
	int count;//сколько треков сейчас в базе
	int capacity;//сколько всего выделено памяти под треки
} Database;

//Объявление функций

void initDatabase(Database* db); //Создание пустой базы
void freeDatabase(Database* db); //освобождение памяти
void addTrack(Database* db); //добавление нового трека
void printTracks(const Database* db); //вывод всех треков на экран
void searchTracks(const Database* db);//поиск треков по 2 параметрам(исполнитель и год)
void deleteTrack(Database* db); //удаление трека по ID
void editTrack(Database* db); //редактирование трека по ID
int saveToFile(const Database* db, const char* filename); //сохранение базы в файл
int loadFromFile(Database* db, const char* filename); //загрузка базы из файла

#endif // TRACK_H
