#include "shared.h"
#include <string.h>
#include <stdlib.h>

void* select_record(FILE *db, int id, size_t size) {
    static unsigned char buffer[256];
    fseek(db, id * size, SEEK_SET);
    if (fread(buffer, size, 1, db) != 1) return NULL;
    return buffer;
}

int delete_record(FILE *db, int id, size_t size) {
    int flag = 1;
    fseek(db, id * size + size - sizeof(int), SEEK_SET);
    return fwrite(&flag, sizeof(int), 1, db) == 1 ? 0 : -1;
}

int insert_record(FILE *db, void *entity, size_t size) {
    fseek(db, 0, SEEK_END);
    return fwrite(entity, size, 1, db) == 1 ? 0 : -1;
}

int update_record(FILE *db, int id, void *entity, size_t size) {
    fseek(db, id * size, SEEK_SET);
    return fwrite(entity, size, 1, db) == 1 ? 0 : -1;
}

// Заглушки для агрегационных функций
void get_active_modules(FILE *modules_db, FILE *events_db) {
    (void)modules_db;
    (void)events_db;
    printf("Active modules functionality - TODO\n");
}

void get_modules_on_first_level(FILE *modules_db) {
    (void)modules_db;
    printf("Modules on first level functionality - TODO\n");
}

void protect_main_module(FILE *modules_db, FILE *levels_db, FILE *events_db) {
    (void)modules_db;
    (void)levels_db;
    (void)events_db;
    printf("Security protocol: protect main module - TODO\n");
}