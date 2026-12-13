#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NUM_FLIGHTS 4
#define NUM_SEATS 128
#define NAME_LEN 50
#define FLIGHT_CODE_LEN 16

typedef struct {
    int id;                 /* Seat identification number (1..128) */
    int assigned;           /* 1 if assigned, 0 if empty */
    char last_name[NAME_LEN];
    char first_name[NAME_LEN];
} Seat;

/* Clear remaining characters up to newline from stdin */
static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

/* Read a trimmed line into buf; returns 1 on success, 0 on EOF */
static int read_line(char *buf, size_t size) {
    if (!fgets(buf, (int)size, stdin)) {
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        clear_input_buffer();
    }
    return 1;
}

/* Read a single non-whitespace choice character */
static char read_choice(void) {
    char line[32];
    if (!read_line(line, sizeof(line))) {
        return '\0';
    }
    for (size_t i = 0; line[i] != '\0'; i++) {
        if (!isspace((unsigned char)line[i])) {
            return (char)tolower((unsigned char)line[i]);
        }
    }
    return '\0';
}

static void init_flights(Seat seats[NUM_FLIGHTS][NUM_SEATS],
                         char flight_numbers[NUM_FLIGHTS][FLIGHT_CODE_LEN],
                         const char *direction[NUM_FLIGHTS]) {
    /* 2 Outbound (indices 0, 1) and 2 Inbound (indices 2, 3) */
    snprintf(flight_numbers[0], FLIGHT_CODE_LEN, "CA101");
    snprintf(flight_numbers[1], FLIGHT_CODE_LEN, "CA102");
    snprintf(flight_numbers[2], FLIGHT_CODE_LEN, "CA201");
    snprintf(flight_numbers[3], FLIGHT_CODE_LEN, "CA202");

    direction[0] = "Outbound";
    direction[1] = "Outbound";
    direction[2] = "Inbound";
    direction[3] = "Inbound";

    for (int f = 0; f < NUM_FLIGHTS; f++) {
        for (int s = 0; s < NUM_SEATS; s++) {
            seats[f][s].id = s + 1;
            seats[f][s].assigned = 0;
            seats[f][s].last_name[0] = '\0';
            seats[f][s].first_name[0] = '\0';
        }
    }
}

static int find_flight_index(const char *input,
                             char flight_numbers[NUM_FLIGHTS][FLIGHT_CODE_LEN],
                             const char *direction[NUM_FLIGHTS],
                             char expected_dir) {
    char normalized[FLIGHT_CODE_LEN];
    size_t j = 0;
    for (size_t i = 0; input[i] != '\0' && j + 1 < FLIGHT_CODE_LEN; i++) {
        if (!isspace((unsigned char)input[i])) {
            normalized[j++] = (char)toupper((unsigned char)input[i]);
        }
    }
    normalized[j] = '\0';

    for (int f = 0; f < NUM_FLIGHTS; f++) {
        if (strcmp(normalized, flight_numbers[f]) == 0) {
            char dir_code = (char)tolower((unsigned char)direction[f][0]);
            if (dir_code == expected_dir) {
                return f;
            }
            printf("Flight %s is an %s flight, not %s.\n",
                   flight_numbers[f],
                   direction[f],
                   (expected_dir == 'o') ? "Outbound" : "Inbound");
            return -1;
        }
    }
    return -1;
}

static void show_empty_count(const Seat flight_seats[NUM_SEATS], const char *flight_no) {
    int empty = 0;
    for (int i = 0; i < NUM_SEATS; i++) {
        if (!flight_seats[i].assigned) {
            empty++;
        }
    }
    printf("\nFlight %s: %d empty seat(s) out of %d.\n", flight_no, empty, NUM_SEATS);
}

static void show_empty_seats(const Seat flight_seats[NUM_SEATS], const char *flight_no) {
    int empty = 0;
    printf("\nFlight %s - Empty Seats:\n", flight_no);
    for (int i = 0; i < NUM_SEATS; i++) {
        if (!flight_seats[i].assigned) {
            printf("  Seat %d\n", flight_seats[i].id);
            empty++;
        }
    }
    if (empty == 0) {
        printf("  No empty seats available.\n");
    }
}

/* Comparator for sorting seats alphabetically by last name, then first name.
   Unassigned seats are placed after assigned seats (or ordered by seat ID). */
static int compare_seats_alpha(const void *a, const void *b) {
    const Seat *sa = (const Seat *)a;
    const Seat *sb = (const Seat *)b;

    if (sa->assigned && !sb->assigned) return -1;
    if (!sa->assigned && sb->assigned) return 1;
    if (!sa->assigned && !sb->assigned) {
        return (sa->id > sb->id) - (sa->id < sb->id);
    }

    int cmp_last = strcmp(sa->last_name, sb->last_name);
    if (cmp_last != 0) {
        return cmp_last;
    }
    int cmp_first = strcmp(sa->first_name, sb->first_name);
    if (cmp_first != 0) {
        return cmp_first;
    }
    return (sa->id > sb->id) - (sa->id < sb->id);
}

static void show_alphabetical_seats(const Seat flight_seats[NUM_SEATS], const char *flight_no) {
    Seat copy[NUM_SEATS];
    memcpy(copy, flight_seats, sizeof(copy));
    qsort(copy, NUM_SEATS, sizeof(Seat), compare_seats_alpha);

    printf("\nFlight %s - Alphabetical List of Assigned Seats:\n", flight_no);
    int count = 0;
    for (int i = 0; i < NUM_SEATS; i++) {
        if (copy[i].assigned) {
            printf("  %-18s, %-15s -> Seat %d\n",
                   copy[i].last_name, copy[i].first_name, copy[i].id);
            count++;
        }
    }
    if (count == 0) {
        printf("  No seats are currently assigned.\n");
    }
}

static void assign_seat(Seat flight_seats[NUM_SEATS], const char *flight_no) {
    char line[64];
    int seat_num = 0;

    printf("\nFlight %s - Assign a Seat (enter 0 to abort):\n", flight_no);
    while (1) {
        printf("Enter seat number (1-%d) or 0 to abort: ", NUM_SEATS);
        if (!read_line(line, sizeof(line))) {
            return;
        }
        if (strcmp(line, "0") == 0) {
            printf("Assignment aborted.\n");
            return;
        }
        char *endptr = NULL;
        long val = strtol(line, &endptr, 10);
        if (endptr == line || *endptr != '\0' || val < 1 || val > NUM_SEATS) {
            printf("Invalid seat number. Enter a value from 1 to %d, or 0 to abort.\n", NUM_SEATS);
            continue;
        }
        seat_num = (int)val;
        if (flight_seats[seat_num - 1].assigned) {
            printf("Seat %d is already assigned to %s %s.\n",
                   seat_num,
                   flight_seats[seat_num - 1].first_name,
                   flight_seats[seat_num - 1].last_name);
            continue;
        }
        break;
    }

    char first[NAME_LEN];
    char last[NAME_LEN];

    printf("Enter customer first name (or type ABORT to cancel): ");
    if (!read_line(first, sizeof(first)) || strcmp(first, "ABORT") == 0 || strcmp(first, "abort") == 0) {
        printf("Assignment aborted.\n");
        return;
    }
    if (first[0] == '\0') {
        printf("First name cannot be empty. Assignment aborted.\n");
        return;
    }

    printf("Enter customer last name (or type ABORT to cancel): ");
    if (!read_line(last, sizeof(last)) || strcmp(last, "ABORT") == 0 || strcmp(last, "abort") == 0) {
        printf("Assignment aborted.\n");
        return;
    }
    if (last[0] == '\0') {
        printf("Last name cannot be empty. Assignment aborted.\n");
        return;
    }

    flight_seats[seat_num - 1].assigned = 1;
    snprintf(flight_seats[seat_num - 1].first_name, NAME_LEN, "%s", first);
    snprintf(flight_seats[seat_num - 1].last_name, NAME_LEN, "%s", last);
    printf("Seat %d assigned to %s %s on flight %s.\n",
           seat_num, first, last, flight_no);
}

static void delete_seat_assignment(Seat flight_seats[NUM_SEATS], const char *flight_no) {
    char line[64];

    printf("\nFlight %s - Delete a Seat Assignment (enter 0 to abort):\n", flight_no);
    while (1) {
        printf("Enter assigned seat number (1-%d) to clear, or 0 to abort: ", NUM_SEATS);
        if (!read_line(line, sizeof(line))) {
            return;
        }
        if (strcmp(line, "0") == 0) {
            printf("Deletion aborted.\n");
            return;
        }
        char *endptr = NULL;
        long val = strtol(line, &endptr, 10);
        if (endptr == line || *endptr != '\0' || val < 1 || val > NUM_SEATS) {
            printf("Invalid seat number. Enter a value from 1 to %d, or 0 to abort.\n", NUM_SEATS);
            continue;
        }
        int idx = (int)val - 1;
        if (!flight_seats[idx].assigned) {
            printf("Seat %d is already empty.\n", flight_seats[idx].id);
            continue;
        }
        printf("Removed assignment for %s %s from seat %d.\n",
               flight_seats[idx].first_name, flight_seats[idx].last_name, flight_seats[idx].id);
        flight_seats[idx].assigned = 0;
        flight_seats[idx].first_name[0] = '\0';
        flight_seats[idx].last_name[0] = '\0';
        return;
    }
}

static void run_third_menu(Seat flight_seats[NUM_SEATS], const char *flight_no) {
    while (1) {
        printf("\n--- Flight %s Menu ---\n", flight_no);
        printf("a) Show number of empty seats\n");
        printf("b) Show list of empty seats\n");
        printf("c) Show alphabetical list of seats\n");
        printf("d) Assign a customer to a seat assignment\n");
        printf("e) Delete a seat assignment\n");
        printf("f) Return to Main menu\n");
        printf("To choose a function, enter its letter label: ");

        char choice = read_choice();
        switch (choice) {
            case 'a':
                show_empty_count(flight_seats, flight_no);
                break;
            case 'b':
                show_empty_seats(flight_seats, flight_no);
                break;
            case 'c':
                show_alphabetical_seats(flight_seats, flight_no);
                break;
            case 'd':
                assign_seat(flight_seats, flight_no);
                break;
            case 'e':
                delete_seat_assignment(flight_seats, flight_no);
                break;
            case 'f':
                return;
            default:
                printf("Invalid option. Please enter a letter from a to f.\n");
                break;
        }
    }
}

static void run_second_menu(Seat seats[NUM_FLIGHTS][NUM_SEATS],
                            char flight_numbers[NUM_FLIGHTS][FLIGHT_CODE_LEN],
                            const char *direction[NUM_FLIGHTS],
                            char dir_filter) {
    while (1) {
        printf("\n--- %s Flight Menu ---\n",
               (dir_filter == 'o') ? "Outbound" : "Inbound");
        printf("a) Flight Number\n");
        printf("b) Back to Main\n");
        printf("To choose a function, enter its letter label: ");

        char choice = read_choice();
        if (choice == 'b') {
            return;
        } else if (choice == 'a') {
            printf("Available %s flights: ",
                   (dir_filter == 'o') ? "Outbound" : "Inbound");
            for (int f = 0; f < NUM_FLIGHTS; f++) {
                if (tolower((unsigned char)direction[f][0]) == dir_filter) {
                    printf("%s ", flight_numbers[f]);
                }
            }
            printf("\nEnter flight number (or type BACK to abort): ");

            char input[FLIGHT_CODE_LEN];
            if (!read_line(input, sizeof(input))) {
                return;
            }
            if (strcmp(input, "BACK") == 0 || strcmp(input, "back") == 0) {
                continue;
            }

            int idx = find_flight_index(input, flight_numbers, direction, dir_filter);
            if (idx < 0) {
                printf("Invalid flight number for this direction.\n");
            } else {
                run_third_menu(seats[idx], flight_numbers[idx]);
            }
        } else {
            printf("Invalid option. Please enter 'a' or 'b'.\n");
        }
    }
}

int main(void) {
    Seat seats[NUM_FLIGHTS][NUM_SEATS];
    char flight_numbers[NUM_FLIGHTS][FLIGHT_CODE_LEN];
    const char *direction[NUM_FLIGHTS];

    init_flights(seats, flight_numbers, direction);

    while (1) {
        printf("\n=== Colossus Airlines Main Menu ===\n");
        printf("a) Outbound Flight\n");
        printf("b) Inbound Flight\n");
        printf("c) Quit\n");
        printf("To choose a function, enter its letter label: ");

        char choice = read_choice();
        switch (choice) {
            case 'a':
                run_second_menu(seats, flight_numbers, direction, 'o');
                break;
            case 'b':
                run_second_menu(seats, flight_numbers, direction, 'i');
                break;
            case 'c':
                printf("Thank you for flying Colossus Airlines. Goodbye!\n");
                return 0;
            default:
                printf("Invalid option. Please enter 'a', 'b', or 'c'.\n");
                break;
        }
    }
}
