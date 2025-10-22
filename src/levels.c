#include <stdlib.h>

#include "shared.h"

Level *select_level(FILE *db, int id) {
    long position;
    if (binary_search_in_levels_index(id, &position)) {
        return (Level *)select_record_at_position(db, position, sizeof(Level));
    } else {
        build_levels_index(db);
        if (binary_search_in_levels_index(id, &position)) {
            return (Level *)select_record_at_position(db, position, sizeof(Level));
        }
    }
    return NULL;
}

int delete_level(FILE *db, int id) { return delete_record(db, id, sizeof(Level)); }

int insert_level(FILE *db, Level *level) {
    int result = insert_record(db, level, sizeof(Level));
    if (result == 0) {
        build_levels_index(db);
    }
    return result;
}

int update_level(FILE *db, int id, Level *level) {
    int result = update_record(db, id, level, sizeof(Level));
    if (result == 0) {
        build_levels_index(db);
    }
    return result;
}