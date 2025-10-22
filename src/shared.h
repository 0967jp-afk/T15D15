#ifndef SHARED_H
#define SHARED_H

#include <stdio.h>

typedef struct {
    int id;
    char name[30];
    int memory_level;
    int cell;
    int flag_deleted;
} Module;

typedef struct {
    int level_num;
    int cells_count;
    int flag_protected;
} Level;

typedef struct {
    int event_id;
    int module_id;
    int new_status;
    char date[11];  // "dd.mm.yyyy\0" - 10 символов + 1 на нуль-терминатор
    char time[9];   // "hh:mm:ss\0" - 8 символов + 1 на нуль-терминатор
} StatusEvent;

// Структура для индексной записи
typedef struct {
    int id;
    long position;
} IndexRecord;

// Общие операции
void *select_record(FILE *db, int id, size_t size);
int delete_record(FILE *db, int id, size_t size);
int insert_record(FILE *db, void *entity, size_t size);
int update_record(FILE *db, int id, void *entity, size_t size);
void *select_record_at_position(FILE *db, long position, size_t size);

// Специфичные операции для таблиц
Module *select_module(FILE *db, int id);
int delete_module(FILE *db, int id);
int insert_module(FILE *db, Module *module);
int update_module(FILE *db, int id, Module *module);

Level *select_level(FILE *db, int id);
int delete_level(FILE *db, int id);
int insert_level(FILE *db, Level *level);
int update_level(FILE *db, int id, Level *level);

StatusEvent *select_status_event(FILE *db, int id);
int delete_status_event(FILE *db, int id);
int insert_status_event(FILE *db, StatusEvent *event);
int update_status_event(FILE *db, int id, StatusEvent *event);

// Агрегационные запросы
void get_active_modules(FILE *modules_db, FILE *events_db);
void get_modules_on_first_level(FILE *modules_db);
void protect_main_module(FILE *modules_db, FILE *levels_db, FILE *events_db);

// Функции для работы с индексами
void build_modules_index(FILE *modules_db);
int binary_search_in_modules_index(int id, long *position);
void build_levels_index(FILE *levels_db);
int binary_search_in_levels_index(int id, long *position);
void build_status_events_index(FILE *events_db);
int binary_search_in_status_events_index(int id, long *position);

#endif