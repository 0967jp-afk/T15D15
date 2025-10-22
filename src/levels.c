#include "shared.h"
#include <stdlib.h>

Level* select_level(FILE *db, int id) {
    return (Level*)select_record(db, id, sizeof(Level));
}

int delete_level(FILE *db, int id) {
    return delete_record(db, id, sizeof(Level));
}

int insert_level(FILE *db, Level *level) {
    return insert_record(db, level, sizeof(Level));
}

int update_level(FILE *db, int id, Level *level) {
    return update_record(db, id, level, sizeof(Level));
}