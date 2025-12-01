#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define AC3_SEATS 80
#define SL_SEATS 92
#define CC_SEATS 112

#define NAME_LEN 50
#define PNR_LEN 32
#define WAIT_MAX 10
#define MULTI_MAX 3

int ac3[AC3_SEATS] = {0};
int sl[SL_SEATS] = {0};
int cc[CC_SEATS] = {0};

char ac3_names[AC3_SEATS][NAME_LEN] = {""};
char sl_names[SL_SEATS][NAME_LEN] = {""};
char cc_names[CC_SEATS][NAME_LEN] = {""};

char ac3_pnr[AC3_SEATS][PNR_LEN] = {""};
char sl_pnr[SL_SEATS][PNR_LEN] = {""};
char cc_pnr[CC_SEATS][PNR_LEN] = {""};

char ac3_wait[WAIT_MAX][NAME_LEN] = {""};
int ac3_wait_count = 0;

char sl_wait[WAIT_MAX][NAME_LEN] = {""};
int sl_wait_count = 0;

char cc_wait[WAIT_MAX][NAME_LEN] = {""};
int cc_wait_count = 0;
void clearLine()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void readLine(char *buf, size_t size)
{
    if (fgets(buf, (int)size, stdin) == NULL)
    {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

void generatePNR(char *out, size_t outSize, const char *clsAbbr, int seatNo)
{
    static unsigned long counter = 1020;
    time_t t = time(NULL);
    unsigned long timepart = (unsigned long)(t % 100200);
    counter++;

    snprintf(out, outSize, "%s%03d-%05lu-%lu", clsAbbr, seatNo, timepart, counter);
}

void displaySeats(int *seats, char names[][NAME_LEN], char pnrs[][PNR_LEN], int size, const char *cls)
{
    printf("\n %s Seat Status \n", cls);
    for (int i = 0; i < size; ++i)
    {
        printf("Seat %3d: ", i + 1);
        if (seats[i])
        {
            printf("Booked");
            if (pnrs[i][0])
                printf(" | PNR: %s", pnrs[i]);
            if (names[i][0])
                printf(" | Name: %s", names[i]);
        }
        else
        {
            printf("Available");
        }
        printf("\n");
    }
}

int countAvailable(const int *seats, int size)
{
    int c = 0;
    for (int i = 0; i < size; i++)
        if (!seats[i])
            c++;
    return c;
}

int waitlist_push(char wait[][NAME_LEN], int *count, const char *name)
{
    if (*count >= WAIT_MAX)
        return -1;
    strncpy(wait[*count], name, NAME_LEN - 1);
    wait[*count][NAME_LEN - 1] = '\0';
    (*count)++;
    return 0;
}

int waitlist_pop(char wait[][NAME_LEN], int *count, char *outName)
{
    if (*count <= 0)
        return -1;
    strncpy(outName, wait[0], NAME_LEN - 1);
    outName[NAME_LEN - 1] = '\0';

    for (int i = 1; i < *count; ++i)
    {
        strncpy(wait[i - 1], wait[i], NAME_LEN);
    }
    wait[*count - 1][0] = '\0';
    (*count)--;
    return 0;
}

void printTicket(const char *name, const char *clss, int seatNo, const char *pnr,
                 const char *from, const char *to, const char *date)
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    printf("\n------------------------------\n");
    printf("         TRAIN TICKET(HAPPY JOURNEY)\n");
    printf("------------------------------\n");
    printf("Name    : %s\n", name);
    printf("Class   : %s\n", clss);
    printf("Seat No : %d\n", seatNo);
    printf("PNR     : %s\n", pnr);
    printf("From    : %s\n", from);
    printf("To      : %s\n", to);
    printf("Date    : %s\n", date);
    printf("Issued  : %04d-%02d-%02d %02d:%02d:%02d\n",
           tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
    printf("------------------------------\n");
}

int assignSeat(int *seats, char names[][NAME_LEN], char pnrs[][PNR_LEN],
               int size, const char *abbr, const char *passName)
{
    for (int i = 0; i < size; ++i)
    {
        if (!seats[i])
        {
            seats[i] = 1;
            strncpy(names[i], passName, NAME_LEN - 1);
            names[i][NAME_LEN - 1] = '\0';
            generatePNR(pnrs[i], PNR_LEN, abbr, i + 1);
            return i + 1;
        }
    }
    return 0;
}

void bookSingle(int *seats, char names[][NAME_LEN], char pnrs[][PNR_LEN],
                int size, const char *clss, const char *abbr,
                char wait[][NAME_LEN], int *wait_count)
{
    displaySeats(seats, names, pnrs, size, clss);

    int s;
    printf("Enter seat number to book (0 to auto-assign next available): ");
    if (scanf("%d", &s) != 1)
    {
        printf("Invalid input.\n");
        clearLine();
        return;
    }
    clearLine();

    char passenger[NAME_LEN] = "";
    char from[84] = "Unknown", to[84] = "Unknown", date[32] = "Unknown";

    if (s == 0)
    {
        printf("Enter passenger name: ");
        readLine(passenger, NAME_LEN);
    }
    else
    {
        if (s < 1 || s > size || seats[s - 1])
        {
            printf("Invalid or already booked.\n");
            return;
        }
        printf("Enter passenger name: ");
        readLine(passenger, NAME_LEN);
    }

    printf("From: ");
    readLine(from, sizeof(from));
    printf("To: ");
    readLine(to, sizeof(to));
    printf("Travel Date (e.g. 30-11-2025):  ");
    readLine(date, sizeof(date));

    int seatAssigned = 0;
    if (s == 0)
    {
        seatAssigned = assignSeat(seats, names, pnrs, size, abbr, passenger);
        if (seatAssigned == 0)
        {

            if (waitlist_push(wait, wait_count, passenger) == 0)
            {
                printf("No seats available. %s added to waiting list (position %d).\n",
                       passenger, *wait_count);
            }
            else
            {
                printf("Waiting list is full. Cannot add passenger.\n");
            }
            return;
        }
    }
    else
    {

        seats[s - 1] = 1;
        strncpy(names[s - 1], passenger, NAME_LEN - 1);
        names[s - 1][NAME_LEN - 1] = '\0';
        generatePNR(pnrs[s - 1], PNR_LEN, abbr, s);
        seatAssigned = s;
    }

    printf("Seat %d booked for %s in %s.\n", seatAssigned, passenger, clss);
    printf("Your PNR: %s\n", pnrs[seatAssigned - 1]);
    printTicket(passenger, clss, seatAssigned, pnrs[seatAssigned - 1], from, to, date);
}

void bookMultiple(int *seats, char names[][NAME_LEN], char pnrs[][PNR_LEN],
                  int size, const char *clss, const char *abbr,
                  char wait[][NAME_LEN], int *wait_count)
{
    int toBook = 0;
    printf("How many passengers to book (1-%d)? ", MULTI_MAX);
    if (scanf("%d", &toBook) != 1)
    {
        printf("Invalid input.\n");
        clearLine();
        return;
    }
    clearLine();
    if (toBook < 1)
        return;
    if (toBook > MULTI_MAX)
        toBook = MULTI_MAX;

    char from[64], to[64], date[32];
    printf("From: ");
    readLine(from, sizeof(from));
    printf("To: ");
    readLine(to, sizeof(to));
    printf("Travel Date (e.g. 30-11-2025): ");
    readLine(date, sizeof(date));

    for (int i = 0; i < toBook; ++i)
    {
        char pname[NAME_LEN];
        printf("Enter name for passenger %d: ", i + 1);
        readLine(pname, NAME_LEN);

        int seatAssigned = assignSeat(seats, names, pnrs, size, abbr, pname);
        if (seatAssigned > 0)
        {
            printf("Booked %s -> Seat %d | PNR: %s\n", pname, seatAssigned, pnrs[seatAssigned - 1]);
            printTicket(pname, clss, seatAssigned, pnrs[seatAssigned - 1], from, to, date);
        }
        else
        {

            if (waitlist_push(wait, wait_count, pname) == 0)
            {
                printf("No seats. %s added to waiting list (position %d).\n", pname, *wait_count);
            }
            else
            {
                printf("Waiting list full. Could not add %s.\n", pname);
            }
        }
    }
}

void cancelAndReassign(int *seats, char names[][NAME_LEN], char pnrs[][PNR_LEN],
                       int size, const char *clsName, const char *clsAbbr, char wait[][NAME_LEN], int *wait_count)
{
    displaySeats(seats, names, pnrs, size, clsName);
    int s;
    printf("Enter seat number to cancel: ");
    if (scanf("%d", &s) != 1)
    {
        printf("Invalid input.\n");
        clearLine();
        return;
    }
    clearLine();

    if (s < 1 || s > size)
    {
        printf("Invalid seat.\n");
        return;
    }
    if (!seats[s - 1])
    {
        printf("Seat %d is already empty.\n", s);
        return;
    }

    printf("Cancelling Seat %d\n", s);
    printf("Passenger: %s\n", names[s - 1][0] ? names[s - 1] : "N/A");
    printf("PNR: %s\n", pnrs[s - 1][0] ? pnrs[s - 1] : "N/A");

    seats[s - 1] = 0;
    names[s - 1][0] = '\0';
    pnrs[s - 1][0] = '\0';

    char nextName[NAME_LEN];
    if (waitlist_pop(wait, wait_count, nextName) == 0)
    {
        printf("Assigning seat %d to waiting passenger %s\n", s, nextName);
        seats[s - 1] = 1;
        strncpy(names[s - 1], nextName, NAME_LEN - 1);
        names[s - 1][NAME_LEN - 1] = '\0';
        generatePNR(pnrs[s - 1], PNR_LEN, clsAbbr, s);
        printf("Assigned %s -> Seat %d | PNR: %s\n", nextName, s, pnrs[s - 1]);
    }
    else
    {
        printf("No one in waiting list for %s.\n", clsName);
    }
}

void showWaiting(char wait[][NAME_LEN], int wait_count, const char *clss)
{
    printf("\n--- Waiting list for %s (count=%d) ---\n", clss, wait_count);
    if (wait_count == 0)
    {
        printf("Empty\n");
        return;
    }
    for (int i = 0; i < wait_count; ++i)
    {
        printf("%2d. %s\n", i + 1, wait[i]);
    }
}

int saveClass(const char *filename, int *seats, int seatCount,
              char names[][NAME_LEN], char pnrs[][PNR_LEN],
              char wait[][NAME_LEN], int wait_count)
{
    FILE *f = fopen(filename, "wb");
    if (!f)
        return -1;
    if (fwrite(seats, sizeof(int), seatCount, f) != (size_t)seatCount)
    {
        fclose(f);
        return -1;
    }
    if (fwrite(names, NAME_LEN, seatCount, f) != (size_t)seatCount)
    {
        fclose(f);
        return -1;
    }
    if (fwrite(pnrs, PNR_LEN, seatCount, f) != (size_t)seatCount)
    {
        fclose(f);
        return -1;
    }
    if (fwrite(&wait_count, sizeof(int), 1, f) != 1)
    {
        fclose(f);
        return -1;
    }
    if (fwrite(wait, NAME_LEN, WAIT_MAX, f) != (size_t)WAIT_MAX)
    {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

int loadClass(const char *filename, int *seats, int seatCount,
              char names[][NAME_LEN], char pnrs[][PNR_LEN],
              char wait[][NAME_LEN], int *wait_count)
{
    FILE *f = fopen(filename, "rb");
    if (!f)
        return -1;
    if (fread(seats, sizeof(int), seatCount, f) != (size_t)seatCount)
    {
        fclose(f);
        return -1;
    }
    if (fread(names, NAME_LEN, seatCount, f) != (size_t)seatCount)
    {
        fclose(f);
        return -1;
    }
    if (fread(pnrs, PNR_LEN, seatCount, f) != (size_t)seatCount)
    {
        fclose(f);
        return -1;
    }
    if (fread(wait_count, sizeof(int), 1, f) != 1)
    {
        fclose(f);
        return -1;
    }
    if (*wait_count < 0 || *wait_count > WAIT_MAX)
        *wait_count = 0;
    if (fread(wait, NAME_LEN, WAIT_MAX, f) != (size_t)WAIT_MAX)
    {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

void saveAll()
{
    if (saveClass("ac3.dat", ac3, AC3_SEATS, ac3_names, ac3_pnr, ac3_wait, ac3_wait_count) != 0)
        printf("Warning: failed to save ac3.dat\n");
    if (saveClass("sl.dat", sl, SL_SEATS, sl_names, sl_pnr, sl_wait, sl_wait_count) != 0)
        printf("Warning: failed to save sl.dat\n");
    if (saveClass("cc.dat", cc, CC_SEATS, cc_names, cc_pnr, cc_wait, cc_wait_count) != 0)
        printf("Warning: failed to save cc.dat\n");
}

void loadAll()
{
    if (loadClass("ac3.dat", ac3, AC3_SEATS, ac3_names, ac3_pnr, ac3_wait, &ac3_wait_count) == 0)
        printf("Loaded ac3.dat\n");
    if (loadClass("sl.dat", sl, SL_SEATS, sl_names, sl_pnr, sl_wait, &sl_wait_count) == 0)
        printf("Loaded sl.dat\n");
    if (loadClass("cc.dat", cc, CC_SEATS, cc_names, cc_pnr, cc_wait, &cc_wait_count) == 0)
        printf("Loaded cc.dat\n");
}

void initPrebookIfEmpty()
{
    int totalBooked = 0;
    for (int i = 0; i < AC3_SEATS; i++)
        totalBooked += ac3[i];
    for (int i = 0; i < SL_SEATS; i++)
        totalBooked += sl[i];
    for (int i = 0; i < CC_SEATS; i++)
        totalBooked += cc[i];

    if (totalBooked > 0)
        return;

    int ac3_booked[] = {2, 3, 7, 8, 9, 10, 25, 26, 27, 44, 45, 52};
    int sl_booked[] = {1, 5, 6, 12, 18, 19, 20, 33, 34, 50, 51, 70};
    int cc_booked[] = {3, 4, 5, 22, 23, 24, 25, 40, 41, 42, 58, 59};

    for (int i = 0; i < (int)(sizeof(ac3_booked) / sizeof(int)); i++)
    {
        int idx = ac3_booked[i] - 1;
        ac3[idx] = 1;
        strncpy(ac3_names[idx], "Pre-booked", NAME_LEN - 1);
        generatePNR(ac3_pnr[idx], PNR_LEN, "A3", ac3_booked[i]);
    }
    for (int i = 0; i < (int)(sizeof(sl_booked) / sizeof(int)); i++)
    {
        int idx = sl_booked[i] - 1;
        sl[idx] = 1;
        strncpy(sl_names[idx], "Pre-booked", NAME_LEN - 1);
        generatePNR(sl_pnr[idx], PNR_LEN, "SL", sl_booked[i]);
    }
    for (int i = 0; i < (int)(sizeof(cc_booked) / sizeof(int)); i++)
    {
        int idx = cc_booked[i] - 1;
        cc[idx] = 1;
        strncpy(cc_names[idx], "Pre-booked", NAME_LEN - 1);
        generatePNR(cc_pnr[idx], PNR_LEN, "CC", cc_booked[i]);
    }
}

int main()
{
    printf("Starting train booking system...\n");
    loadAll();
    initPrebookIfEmpty();

    int choice = -1;
    while (1)
    {
        printf("\n=== Train Booking (PNR + Waiting + Multi + Save) ===\n");
        printf("1. Book single seat\n");
        printf("2. Book multiple seats (up to 3)\n");
        printf("3. Cancel seat\n");
        printf("4. View seat availability (counts)\n");
        printf("5. View detailed seats (choose class)\n");
        printf("6. View waiting lists\n");
        printf("0. Save & Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Exiting.\n");
            break;
        }
        clearLine();

        if (choice == 0)
        {
            saveAll();
            printf("Saved data. Goodbye!\n");
            break;
        }

        if (choice == 1)
        {
            int clss;
            printf("Select class (1=AC3,2=SL,3=CC): ");
            if (scanf("%d", &clss) != 1)
            {
                clearLine();
                continue;
            }
            clearLine();
            if (clss == 1)
                bookSingle(ac3, ac3_names, ac3_pnr, AC3_SEATS, "AC3", "A3", ac3_wait, &ac3_wait_count);
            else if (clss == 2)
                bookSingle(sl, sl_names, sl_pnr, SL_SEATS, "SL", "SL", sl_wait, &sl_wait_count);
            else if (clss == 3)
                bookSingle(cc, cc_names, cc_pnr, CC_SEATS, "CC", "CC", cc_wait, &cc_wait_count);
            else
                printf("Invalid class.\n");
        }
        else if (choice == 2)
        {
            int clss;
            printf("Select class (1=AC3,2=SL,3=CC): ");
            if (scanf("%d", &clss) != 1)
            {
                clearLine();
                continue;
            }
            clearLine();
            if (clss == 1)
                bookMultiple(ac3, ac3_names, ac3_pnr, AC3_SEATS, "AC3", "A3", ac3_wait, &ac3_wait_count);
            else if (clss == 2)
                bookMultiple(sl, sl_names, sl_pnr, SL_SEATS, "SL", "SL", sl_wait, &sl_wait_count);
            else if (clss == 3)
                bookMultiple(cc, cc_names, cc_pnr, CC_SEATS, "CC", "CC", cc_wait, &cc_wait_count);
            else
                printf("Invalid class.\n");
        }
        else if (choice == 3)
        {
            int clss;
            printf("Select class to cancel from (1=AC3,2=SL,3=CC): ");
            if (scanf("%d", &clss) != 1)
            {
                clearLine();
                continue;
            }
            clearLine();
            if (clss == 1)
                cancelAndReassign(ac3, ac3_names, ac3_pnr, AC3_SEATS, "AC3", "A3", ac3_wait, &ac3_wait_count);
            else if (clss == 2)
                cancelAndReassign(sl, sl_names, sl_pnr, SL_SEATS, "SL", "SL", sl_wait, &sl_wait_count);
            else if (clss == 3)
                cancelAndReassign(cc, cc_names, cc_pnr, CC_SEATS, "CC", "CC", cc_wait, &cc_wait_count);
            else
                printf("Invalid class.\n");
        }
        else if (choice == 4)
        {
            printf("\nSeat Availability Counts:\n");
            printf("AC3: %d available out of %d\n", countAvailable(ac3, AC3_SEATS), AC3_SEATS);
            printf("SL : %d available out of %d\n", countAvailable(sl, SL_SEATS), SL_SEATS);
            printf("CC : %d available out of %d\n", countAvailable(cc, CC_SEATS), CC_SEATS);
        }
        else if (choice == 5)
        {
            int clss;
            printf("Select class to view (1=AC3,2=SL,3=CC): ");
            if (scanf("%d", &clss) != 1)
            {
                clearLine();
                continue;
            }
            clearLine();
            if (clss == 1)
                displaySeats(ac3, ac3_names, ac3_pnr, AC3_SEATS, "AC3");
            else if (clss == 2)
                displaySeats(sl, sl_names, sl_pnr, SL_SEATS, "SL");
            else if (clss == 3)
                displaySeats(cc, cc_names, cc_pnr, CC_SEATS, "CC");
            else
                printf("Invalid class.\n");
        }
        else if (choice == 6)
        {
            showWaiting(ac3_wait, ac3_wait_count, "AC3");
            showWaiting(sl_wait, sl_wait_count, "SL");
            showWaiting(cc_wait, cc_wait_count, "CC");
        }
        else
        {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
