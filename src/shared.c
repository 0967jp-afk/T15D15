#include "shared.h"

#include <stdlib.h>
#include <string.h>

void *select_record(FILE *db, int id, size_t size) {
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

void *select_record_at_position(FILE *db, long position, size_t size) {
    static unsigned char buffer[256];
    fseek(db, position, SEEK_SET);
    if (fread(buffer, size, 1, db) != 1) return NULL;
    return buffer;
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

// Реализация функций для работы с индексами

void build_modules_index(FILE *modules_db) {
    FILE *index_file = fopen("modules_index.db", "wb");
    if (!index_file) return;

    fseek(modules_db, 0, SEEK_SET);
    Module module;
    long position = 0;

    while (fread(&module, sizeof(Module), 1, modules_db) == 1) {
        if (module.flag_deleted == 0) {
            IndexRecord record = {module.id, position};
            fwrite(&record, sizeof(IndexRecord), 1, index_file);
        }
        position += sizeof(Module);
    }

    fclose(index_file);
}

int binary_search_in_modules_index(int id, long *position) {
    FILE *index_file = fopen("modules_index.db", "rb");
    if (!index_file) return 0;

    fseek(index_file, 0, SEEK_END);
    long file_size = ftell(index_file);
    int record_count = file_size / sizeof(IndexRecord);

    if (record_count == 0) {
        fclose(index_file);
        return 0;
    }

    int left = 0, right = record_count - 1;
    int found = 0;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        fseek(index_file, mid * sizeof(IndexRecord), SEEK_SET);

        IndexRecord record;
        if (fread(&record, sizeof(IndexRecord), 1, index_file) != 1) break;

        if (record.id == id) {
            *position = record.position;
            found = 1;
            break;
        } else if (record.id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    fclose(index_file);
    return found;
}

void build_levels_index(FILE *levels_db) {
    FILE *index_file = fopen("levels_index.db", "wb");
    if (!index_file) return;

    fseek(levels_db, 0, SEEK_SET);
    Level level;
    long position = 0;

    while (fread(&level, sizeof(Level), 1, levels_db) == 1) {
        IndexRecord record = {level.level_num, position};
        fwrite(&record, sizeof(IndexRecord), 1, index_file);
        position += sizeof(Level);
    }

    fclose(index_file);
}

int binary_search_in_levels_index(int id, long *position) {
    FILE *index_file = fopen("levels_index.db", "rb");
    if (!index_file) return 0;

    fseek(index_file, 0, SEEK_END);
    long file_size = ftell(index_file);
    int record_count = file_size / sizeof(IndexRecord);

    if (record_count == 0) {
        fclose(index_file);
        return 0;
    }

    int left = 0, right = record_count - 1;
    int found = 0;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        fseek(index_file, mid * sizeof(IndexRecord), SEEK_SET);

        IndexRecord record;
        if (fread(&record, sizeof(IndexRecord), 1, index_file) != 1) break;

        if (record.id == id) {
            *position = record.position;
            found = 1;
            break;
        } else if (record.id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    fclose(index_file);
    return found;
}

void build_status_events_index(FILE *events_db) {
    FILE *index_file = fopen("status_events_index.db", "wb");
    if (!index_file) return;

    fseek(events_db, 0, SEEK_SET);
    StatusEvent event;
    long position = 0;

    while (fread(&event, sizeof(StatusEvent), 1, events_db) == 1) {
        IndexRecord record = {event.event_id, position};
        fwrite(&record, sizeof(IndexRecord), 1, index_file);
        position += sizeof(StatusEvent);
    }

    fclose(index_file);
}

int binary_search_in_status_events_index(int id, long *position) {
    FILE *index_file = fopen("status_events_index.db", "rb");
    if (!index_file) return 0;

    fseek(index_file, 0, SEEK_END);
    long file_size = ftell(index_file);
    int record_count = file_size / sizeof(IndexRecord);

    if (record_count == 0) {
        fclose(index_file);
        return 0;
    }

    int left = 0, right = record_count - 1;
    int found = 0;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        fseek(index_file, mid * sizeof(IndexRecord), SEEK_SET);

        IndexRecord record;
        if (fread(&record, sizeof(IndexRecord), 1, index_file) != 1) break;

        if (record.id == id) {
            *position = record.position;
            found = 1;
            break;
        } else if (record.id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    fclose(index_file);
    return found;
}