#include "shared.h"
#include <stdlib.h>

Module* select_module(FILE *db, int id) {
    return (Module*)select_record(db, id, sizeof(Module));
}

int delete_module(FILE *db, int id) {
    return delete_record(db, id, sizeof(Module));
}

int insert_module(FILE *db, Module *module) {
    return insert_record(db, module, sizeof(Module));
}

int update_module(FILE *db, int id, Module *module) {
    return update_record(db, id, module, sizeof(Module));
}