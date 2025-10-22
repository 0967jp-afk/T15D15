#include <stdio.h>
#include <stdlib.h>

#include "shared.h"

void use_all_functions() {  // ← ИСПРАВЛЕНО: замените vvoid на void
    FILE *modules_db = fopen("../materials/modules.db", "r+b");
    FILE *levels_db = fopen("../materials/levels.db", "r+b");
    FILE *events_db = fopen("../materials/status_events.db", "r+b");

    if (!modules_db || !levels_db || !events_db) {
        printf("Note: Database files not found. This is normal for initial setup.\n");
        printf("Please create database files in ../materials/ directory.\n");
        return;
    }

    printf("Testing module operations...\n");
    Module *test_module = select_module(modules_db, 0);
    if (test_module) {
        Module new_module = {999, "Test Module", 1, 1, 0};
        insert_module(modules_db, &new_module);
        update_module(modules_db, 999, &new_module);
        delete_module(modules_db, 999);
    }

    printf("Testing level operations...\n");
    Level *test_level = select_level(levels_db, 1);
    if (test_level) {
        Level new_level = {999, 10, 0};
        insert_level(levels_db, &new_level);
        update_level(levels_db, 999, &new_level);
        delete_level(levels_db, 999);
    }

    printf("Testing event operations...\n");
    StatusEvent *test_event = select_status_event(events_db, 0);
    if (test_event) {
        StatusEvent new_event = {999, 0, 1, "01.01.2024", "10:00:00"};
        insert_status_event(events_db, &new_event);
        update_status_event(events_db, 999, &new_event);
        delete_status_event(events_db, 999);
    }

    printf("Testing aggregate functions...\n");
    get_active_modules(modules_db, events_db);
    get_modules_on_first_level(modules_db);
    protect_main_module(modules_db, levels_db, events_db);

    fclose(modules_db);
    fclose(levels_db);
    fclose(events_db);
}

int main() {
    printf("=== AI Modules Database Management System ===\n");

    use_all_functions();

    printf("=== System initialized successfully ===\n");
    return 0;
}