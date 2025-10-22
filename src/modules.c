#include <stdlib.h>

#include "shared.h"

Module *select_module(FILE *db, int id) {
    long position;
    if (binary_search_in_modules_index(id, &position)) {
        return (Module *)select_record_at_position(db, position, sizeof(Module));
    } else {
        // Если индекс не нашел, пробуем построить индекс и повторить поиск
        build_modules_index(db);
        if (binary_search_in_modules_index(id, &position)) {
            return (Module *)select_record_at_position(db, position, sizeof(Module));
        }
    }
    return NULL;
}

int delete_module(FILE *db, int id) {
    Module *module = select_module(db, id);
    if (!module) return -1;

    module->flag_deleted = 1;
    long position;
    if (binary_search_in_modules_index(id, &position)) {
        fseek(db, position, SEEK_SET);
        int result = fwrite(module, sizeof(Module), 1, db) == 1 ? 0 : -1;
        // УБРАН вызов free(module) - так как module указывает на статический буфер
        if (result == 0) {
            build_modules_index(db);  // Перестраиваем индекс после удаления
        }
        return result;
    }
    // УБРАН вызов free(module)
    return -1;
}

int insert_module(FILE *db, Module *module) {
    fseek(db, 0, SEEK_END);
    int result = fwrite(module, sizeof(Module), 1, db) == 1 ? 0 : -1;
    if (result == 0) {
        build_modules_index(db);  // Перестраиваем индекс после вставки
    }
    return result;
}

int update_module(FILE *db, int id, Module *module) {
    long position;
    if (binary_search_in_modules_index(id, &position)) {
        fseek(db, position, SEEK_SET);
        int result = fwrite(module, sizeof(Module), 1, db) == 1 ? 0 : -1;
        if (result == 0) {
            build_modules_index(db);  // Перестраиваем индекс после обновления
        }
        return result;
    }
    return -1;
}