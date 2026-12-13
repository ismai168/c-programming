# Module 3: Colossus Airlines Seat Reservation System

## Problem Statement
Colossus Airlines operates one aircraft with 128 seats across four daily flights (two outbound and two inbound). The program must manage seat reservations using an array of seat structures and an array of flight numbers, provide a three-level menu system, support viewing empty/alphabetical seats, allow assigning and deleting seat reservations with abort options, and return cleanly to the appropriate menus.

## Describe the Solution
- **Data Structures (`Seat` and Arrays):** Defined a `Seat` struct containing seat `id` (`1`–`128`), `assigned` status flag (`0`/`1`), `last_name`, and `first_name`. Stored 128 seats per flight in `seats[4][128]` and flight identifiers in `flight_numbers[4]`.
- **Three-Level Navigation:** Implemented `main()` for the first-level menu (`a` Outbound, `b` Inbound, `c` Quit), `run_second_menu()` for flight selection (`a` Flight Number, `b` Back to Main), and `run_third_menu()` for seat operations (`a`–`f`), returning to the main menu only on `f`.
- **Seat Operations & Abort Handling:** Used `qsort()` to display assigned passengers alphabetically by last name then first name, and allowed users to enter `0` or `ABORT` during seat assignment and deletion to cancel without modifying data.

## Pros and Cons of Your Solution
### Pros
- Fixed-size stack arrays avoid dynamic memory leaks and heap fragmentation for a known 4-flight × 128-seat model.
- Input validation (`strtol` and `fgets`) prevents buffer overflows and malformed numeric input.
- Clear separation of menu navigation and seat operations makes the code easy to read and extend.

### Cons
- Reservation data lives only in memory and resets when the program exits (no file persistence).
- Flight numbers and seat capacity are compile-time constants rather than configurable at runtime.
- Alphabetical sort currently lists assigned seats rather than all 128 seat slots.

## Screenshots
<!-- Add screenshots or a link to your screen recording showing inputs and outputs for menus, assignments, deletions, and aborts. -->
<img width="1750" height="1546" alt="image" src="https://github.com/user-attachments/assets/26cc3c00-0542-47fe-a0c3-674402e93156" />
<img width="1750" height="1544" alt="image" src="https://github.com/user-attachments/assets/99e21190-3228-4196-b8ab-d545dcc94da8" />

