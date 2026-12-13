# Colossus Airlines Reservation System (Persistent Storage)

## Problem Statement
The Module 3 Colossus Airlines reservation system stored booking data only in memory, meaning all reservations were lost when the program exited. This module extends the system using C File I/O and Abstract Data Type (ADT) design so reservations are loaded automatically at startup and persisted across sessions.

## Describe the Solution
- **ADT Encapsulation (`ReservationDB`):** Groups the dynamic `Reservation` array, current record count, allocated capacity, and next reservation ID behind operations (`db_create`, `db_destroy`, `db_load_from_file`, `db_save_to_file`, `db_add_reservation`, `db_cancel_reservation`, `db_print_all`).
- **File I/O (`reservations.dat`):** Uses `fopen`, `fread`, and `fwrite` in binary mode to write the record count followed by `Reservation` structs after mutations and on exit, then reloads them when the program restarts.
- **Seat Conflict & ID Continuity:** Checks active reservations for matching flight and seat numbers before booking, and recalculates `next_id` from loaded records so new bookings never collide with existing IDs.

## Pros and Cons of your solution
**Pros:**
- Binary file I/O preserves fixed-size fields cleanly without string-parsing overhead or delimiter issues in passenger names.
- Dynamic array resizing (`realloc`) handles growing reservation lists without a hard-coded small cap.
- Saving on updates and exit reduces the chance of losing recent changes.

**Cons:**
- Binary files are not human-readable in a plain text editor and can break if struct layout changes across architectures or compilers.
- Rewriting the entire file on each save is simple for small datasets but less efficient than append/index strategies for very large datasets.

## Screenshots
Add screenshots or a screen-recording link showing:
1. Initial run creating bookings and saving to `reservations.dat`.
2. Restarting the program and viewing previously saved reservations loaded from disk.
3. Cancelling a reservation and verifying the updated state persists across another restart.
4. <img width="1753" height="1542" alt="image" src="https://github.com/user-attachments/assets/e4b70bb6-e497-4720-9620-2bfe565cc983" />
<img width="1756" height="1551" alt="image" src="https://github.com/user-attachments/assets/27f8ffb9-fcc4-46aa-b842-c361364aa3f4" />
<img width="1734" height="1543" alt="image" src="https://github.com/user-attachments/assets/a2e1f735-2495-42f4-b833-aac37b076d37" />


