#include "shared.h"
#include <stdlib.h>

StatusEvent* select_status_event(FILE *db, int id) {
    return (StatusEvent*)select_record(db, id, sizeof(StatusEvent));
}

int delete_status_event(FILE *db, int id) {
    return delete_record(db, id, sizeof(StatusEvent));
}

int insert_status_event(FILE *db, StatusEvent *event) {
    return insert_record(db, event, sizeof(StatusEvent));
}

int update_status_event(FILE *db, int id, StatusEvent *event) {
    return update_record(db, id, event, sizeof(StatusEvent));
}