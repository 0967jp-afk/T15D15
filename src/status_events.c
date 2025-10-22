#include <stdlib.h>

#include "shared.h"

StatusEvent *select_status_event(FILE *db, int id) {
    long position;
    if (binary_search_in_status_events_index(id, &position)) {
        return (StatusEvent *)select_record_at_position(db, position, sizeof(StatusEvent));
    } else {
        build_status_events_index(db);
        if (binary_search_in_status_events_index(id, &position)) {
            return (StatusEvent *)select_record_at_position(db, position, sizeof(StatusEvent));
        }
    }
    return NULL;
}

int delete_status_event(FILE *db, int id) { return delete_record(db, id, sizeof(StatusEvent)); }

int insert_status_event(FILE *db, StatusEvent *event) {
    int result = insert_record(db, event, sizeof(StatusEvent));
    if (result == 0) {
        build_status_events_index(db);
    }
    return result;
}

int update_status_event(FILE *db, int id, StatusEvent *event) {
    int result = update_record(db, id, event, sizeof(StatusEvent));
    if (result == 0) {
        build_status_events_index(db);
    }
    return result;
}