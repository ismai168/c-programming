#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "reservations.dat"
#define MAX_NAME_LEN 64
#define MAX_FLIGHT_LEN 16
#define MAX_SEAT_LEN 8
#define INITIAL_CAPACITY 16

typedef struct {
    int id;
    char passenger_name[MAX_NAME_LEN];
    char flight_number[MAX_FLIGHT_LEN];
    char seat_number[MAX_SEAT_LEN];
    int active; /* 1 = reserved, 0 = cancelled */
} Reservation;

/* ADT struct holding dynamic storage and metadata */
typedef struct {
    Reservation *items;
    size_t count;
    size_t capacity;
    int next_id;
} ReservationDB;

/* --- ADT Operations --- */

static int db_ensure_capacity(ReservationDB *db, size_t needed) {
    if (needed <= db->capacity) {
        return 1;
    }
    size_t new_cap = db->capacity == 0 ? INITIAL_CAPACITY : db->capacity * 2;
    while (new_cap < needed) {
        new_cap *= 2;
    }
    Reservation *resized = realloc(db->items, new_cap * sizeof(Reservation));
    if (!resized) {
        return 0;
    }
    db->items = resized;
    db->capacity = new_cap;
    return 1;
}

ReservationDB *db_create(void) {
    ReservationDB *db = calloc(1, sizeof(ReservationDB));
    if (!db) {
        return NULL;
    }
    db->next_id = 1;
    if (!db_ensure_capacity(db, INITIAL_CAPACITY)) {
        free(db);
        return NULL;
    }
    return db;
}

void db_destroy(ReservationDB *db) {
    if (!db) {
        return;
    }
    free(db->items);
    free(db);
}

int db_load_from_file(ReservationDB *db, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        /* File may not exist on first run; not an error */
        return 0;
    }

    size_t file_count = 0;
    if (fread(&file_count, sizeof(size_t), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (file_count > 0) {
        if (!db_ensure_capacity(db, file_count)) {
            fclose(fp);
            return -1;
        }
        size_t read_items = fread(db->items, sizeof(Reservation), file_count, fp);
        db->count = read_items;
    }

    int max_id = 0;
    for (size_t i = 0; i < db->count; i++) {
        db->items[i].passenger_name[MAX_NAME_LEN - 1] = '\0';
        db->items[i].flight_number[MAX_FLIGHT_LEN - 1] = '\0';
        db->items[i].seat_number[MAX_SEAT_LEN - 1] = '\0';
        if (db->items[i].id > max_id) {
            max_id = db->items[i].id;
        }
    }
    db->next_id = max_id + 1;

    fclose(fp);
    return 1;
}

int db_save_to_file(const ReservationDB *db, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error opening data file for writing");
        return 0;
    }

    if (fwrite(&db->count, sizeof(size_t), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (db->count > 0) {
        size_t written = fwrite(db->items, sizeof(Reservation), db->count, fp);
        if (written != db->count) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

int db_is_seat_taken(const ReservationDB *db, const char *flight, const char *seat) {
    for (size_t i = 0; i < db->count; i++) {
        if (db->items[i].active &&
            strcmp(db->items[i].flight_number, flight) == 0 &&
            strcmp(db->items[i].seat_number, seat) == 0) {
            return 1;
        }
    }
    return 0;
}

int db_add_reservation(ReservationDB *db, const char *name, const char *flight, const char *seat) {
    if (db_is_seat_taken(db, flight, seat)) {
        return -1;
    }
    if (!db_ensure_capacity(db, db->count + 1)) {
        return 0;
    }

    Reservation *r = &db->items[db->count++];
    r->id = db->next_id++;
    snprintf(r->passenger_name, MAX_NAME_LEN, "%s", name);
    snprintf(r->flight_number, MAX_FLIGHT_LEN, "%s", flight);
    snprintf(r->seat_number, MAX_SEAT_LEN, "%s", seat);
    r->active = 1;
    return r->id;
}

int db_cancel_reservation(ReservationDB *db, int id) {
    for (size_t i = 0; i < db->count; i++) {
        if (db->items[i].id == id && db->items[i].active) {
            db->items[i].active = 0;
            return 1;
        }
    }
    return 0;
}

void db_print_all(const ReservationDB *db, int active_only) {
    int found = 0;
    printf("\n%-5s %-24s %-10s %-8s %-10s\n", "ID", "Passenger", "Flight", "Seat", "Status");
    printf("---------------------------------------------------------------\n");
    for (size_t i = 0; i < db->count; i++) {
        const Reservation *r = &db->items[i];
        if (active_only && !r->active) {
            continue;
        }
        found = 1;
        printf("%-5d %-24s %-10s %-8s %-10s\n",
               r->id,
               r->passenger_name,
               r->flight_number,
               r->seat_number,
               r->active ? "CONFIRMED" : "CANCELLED");
    }
    if (!found) {
        printf("No reservations to display.\n");
    }
    printf("\n");
}

/* --- Input Helpers --- */

static void read_line(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        buffer[0] = '\0';
    }
}

static int read_int(const char *prompt) {
    char line[64];
    read_line(prompt, line, sizeof(line));
    return (int)strtol(line, NULL, 10);
}

static void print_menu(void) {
    printf("=== Colossus Airlines Reservation System ===\n");
    printf("1. Book a reservation\n");
    printf("2. Cancel a reservation\n");
    printf("3. View active reservations\n");
    printf("4. View all reservations (including cancelled)\n");
    printf("5. Save and exit\n");
}

int main(void) {
    ReservationDB *db = db_create();
    if (!db) {
        fprintf(stderr, "Failed to initialize reservation database.\n");
        return EXIT_FAILURE;
    }

    int loaded = db_load_from_file(db, DATA_FILE);
    if (loaded == 1) {
        printf("Loaded %zu existing record(s) from %s.\n\n", db->count, DATA_FILE);
    } else if (loaded == 0) {
        printf("Starting with a new reservation database (%s not found yet).\n\n", DATA_FILE);
    } else {
        fprintf(stderr, "Warning: Could not fully load %s.\n\n", DATA_FILE);
    }

    int running = 1;
    while (running) {
        print_menu();
        int choice = read_int("Enter choice: ");

        if (choice == 1) {
            char name[MAX_NAME_LEN];
            char flight[MAX_FLIGHT_LEN];
            char seat[MAX_SEAT_LEN];

            read_line("Passenger full name: ", name, sizeof(name));
            read_line("Flight number (e.g., COL101): ", flight, sizeof(flight));
            read_line("Seat number (e.g., 12A): ", seat, sizeof(seat));

            if (name[0] == '\0' || flight[0] == '\0' || seat[0] == '\0') {
                printf("Error: Name, flight number, and seat cannot be empty.\n\n");
                continue;
            }

            int res = db_add_reservation(db, name, flight, seat);
            if (res > 0) {
                if (db_save_to_file(db, DATA_FILE)) {
                    printf("Reservation #%d confirmed and saved.\n\n", res);
                } else {
                    printf("Reservation #%d created in memory, but saving failed.\n\n", res);
                }
            } else if (res == -1) {
                printf("Error: Seat %s on flight %s is already taken.\n\n", seat, flight);
            } else {
                printf("Error: Could not add reservation.\n\n");
            }
        } else if (choice == 2) {
            int id = read_int("Enter reservation ID to cancel: ");
            if (db_cancel_reservation(db, id)) {
                db_save_to_file(db, DATA_FILE);
                printf("Reservation #%d cancelled and saved.\n\n", id);
            } else {
                printf("Reservation #%d not found or already cancelled.\n\n", id);
            }
        } else if (choice == 3) {
            db_print_all(db, 1);
        } else if (choice == 4) {
            db_print_all(db, 0);
        } else if (choice == 5) {
            if (db_save_to_file(db, DATA_FILE)) {
                printf("All changes saved to %s. Goodbye!\n", DATA_FILE);
            } else {
                printf("Warning: Failed to save changes to %s.\n", DATA_FILE);
            }
            running = 0;
        } else {
            printf("Invalid choice. Please select 1-5.\n\n");
        }
    }

    db_destroy(db);
    return EXIT_SUCCESS;
}
