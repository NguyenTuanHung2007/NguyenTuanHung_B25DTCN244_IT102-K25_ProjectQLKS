#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

// Room struct
typedef struct
{
    char roomId[10]; // increased size to avoid overflow
    int type;
    double price;
    int status;
} Room;

// Booking struct
typedef struct
{
    char bookId[20];
    char roomId[10];
    char customerName[50];
    int days;
    double totalCost;
} Booking;

// Check if room ID is exist or not
int isRoomIdExists(Room rooms[], int n, char roomId[])
{
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, roomId) == 0)
            return 1;
    }
    return 0;
}

// Check integer
int isNumber(char s[])
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)s[i]))
        {
            return 0;
        }
    }
    return 1;
}

// Delete a character at index
void deleteCharacter(char *string, int index)
{
    int length = strlen(string);
    for (int i = index; i < length - 1; i++)
    {
        string[i] = string[i + 1];
    }
    string[length - 1] = '\0';
}

// Delete all leading spaces
void removeSpaces(char *str)
{
    int index = 0;
    while (str[0] == ' ')
    {
        deleteCharacter(str, index);
    }
}

// Check if string is all space or not
int isOnlySpaces(char *str)
{
    char temp[100];
    strcpy(temp, str);

    removeSpaces(temp); // Delete first blank
    // If first character is gone and string is empty -> all spaces
    if (strlen(temp) == 0)
    {
        return 1;
    }
    return 0;
}

// Check float number
int isFloatNumber(char str[])
{
    int dotCount = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == '.')
        {
            dotCount++;
            if (dotCount > 1)
            {
                return 0;
            }
        }
        else if (!isdigit((unsigned char)str[i]))
        {
            return 0;
        }
    }
    return 1;
}

// Function to check blank
void inputString(char str[], int size, const char *message)
{
    while (1)
    {
        printf("%s", message);
        if (fgets(str, size, stdin) == NULL)
        {
            // EOF or error
            str[0] = '\0';
        }
        else
        {
            str[strcspn(str, "\n")] = 0;
        }

        if (strlen(str) == 0)
        {
            printf("Vui long nhap du lieu! Khong duoc de trong.\n");
            continue;
        }

        if (isOnlySpaces(str))
        {
            printf("Sai cu phap! Khong duoc chi nhap dau cach.\n");
            continue;
        }

        break;
    }
}

// NORMALIZE: trim leading/trailing spaces and collapse multiple spaces to one
void normalizeSpaces(char *dest_string, const char *src)
{
    int i = 0, j = 0;
    int len = strlen(src);

    // Skip leading spaces
    while (i < len && src[i] == ' ')
        i++;

    int in_space = 0;
    for (; i < len; i++)
    {
        char c = src[i];
        if (c == ' ')
        {
            if (!in_space)
            {
                // Write a single space and mark we're in space
                dest_string[j++] = ' ';
                in_space = 1;
            }
            // Else skip additional spaces
        }
        else
        {
            dest_string[j++] = c;
            in_space = 0;
        }
    }

    // Remove trailing space if present
    if (j > 0 && dest_string[j - 1] == ' ')
        j--;

    dest_string[j] = '\0';
}

// Function to check blank at menu
int inputMenuChoice(const char *message)
{
    char buffer[20];

    while (1)
    {
        printf("%s", message);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            buffer[0] = '\0';
        }
        else
        {
            buffer[strcspn(buffer, "\n")] = 0;
        }

        if (strlen(buffer) == 0)
        {
            printf("Vui long khong de trong! Hay nhap lai.\n");
            continue;
        }
        if (!isNumber(buffer))
        {
            printf("Chi duoc nhap so! Hay nhap lai.\n");
            continue;
        }
        // Convert string to int
        return atoi(buffer);
    }
}

// Function to add room
void inputRoom(Room rooms[], int *n)
{
    int index;
    int currentIndex = *n;

    // Input number of room
    char indexStr[10];
    while (1)
    {
        inputString(indexStr, 10, "Nhap so luong phong muon them: ");
        if (!isNumber(indexStr))
        {
            printf("Vui long nhap so nguyen!\n");
            continue;
        }
        // Convert string to int
        index = atoi(indexStr);
        break;
    }

    for (int i = 0; i < index; i++)
    {
        printf("\n+------------------ NHAP PHONG THU %d ------------------+\n", currentIndex + i + 1);

        // Input Room ID
        while (1)
        {
            inputString(rooms[currentIndex + i].roomId, 10, "Nhap so phong: ");

            if (isRoomIdExists(rooms, currentIndex + i, rooms[currentIndex + i].roomId))
            {
                printf("Room ID da ton tai! Nhap cai khac.\n");
                continue;
            }
            break;
        }

        // Input type
        char typeStr[20];
        while (1)
        {
            inputString(typeStr, 20, "Nhap loai phong (chi nhap so): ");
            if (!isNumber(typeStr))
            {
                printf("Loai phong chi duoc chua chu so!\n");
                continue;
            }

            rooms[currentIndex + i].type = atoi(typeStr);
            if (rooms[currentIndex + i].type != 1 && rooms[currentIndex + i].type != 2)
            {
                printf("Chi co loai phong Don (1) hoac Doi (2). Vui long nhap lai.\n");
                continue;
            }
            break;
        }

        // Input price
        char priceStr[20];
        while (1)
        {
            inputString(priceStr, 20, "Nhap gia phong: ");
            if (!isFloatNumber(priceStr))
            {
                printf("Gia phong chi duoc la so! (co the co 1 dau .)\n");
                continue;
            }
            // Convert string to float
            rooms[currentIndex + i].price = atof(priceStr);
            break;
        }

        rooms[currentIndex + i].status = 0;
    }

    *n += index;
}

// Demo room
void generateDemoRooms(Room rooms[], int *n)
{
    Room demo[20] = {
        {"P101", 1, 200, 0},
        {"P102", 1, 250, 1},
        {"P103", 1, 220, 0},
        {"P104", 1, 230, 2},
        {"P105", 1, 240, 0},

        {"P201", 2, 350, 0},
        {"P202", 2, 380, 1},
        {"P203", 2, 360, 0},
        {"P204", 2, 390, 0},
        {"P205", 2, 370, 2},

        {"P301", 1, 260, 0},
        {"P302", 1, 270, 1},
        {"P303", 1, 280, 0},
        {"P304", 1, 290, 0},
        {"P305", 1, 295, 2},

        {"P401", 2, 400, 0},
        {"P402", 2, 420, 1},
        {"P403", 2, 410, 0},
        {"P404", 2, 430, 0},
        {"P405", 2, 450, 2}};

    for (int i = 0; i < 20; i++)
    {
        rooms[i] = demo[i];
    }

    *n = 20;
}

// Function to update room changes
void updateRooms(Room rooms[], int n, char roomId[])
{
    int found = -1;

    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, roomId) == 0)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("\nKhong tim thay ID phong \"%s\".\n", roomId);
        return;
    }

    if (rooms[found].status == 1)
    {
        printf("Phong \"%s\" dang duoc thue. Khong the cap nhat loai phong hoac gia!\n", roomId);
        return;
    }

    printf("+------------------ CAP NHAT PHONG %s ------------------+\n", roomId);

    // Input type
    char typeStr[20];
    while (1)
    {
        inputString(typeStr, 20, "Nhap loai phong (chi nhap so): ");
        if (!isNumber(typeStr))
        {
            printf("Loai phong chi duoc chua chu so!\n");
            continue;
        }
        rooms[found].type = atoi(typeStr);

        if (rooms[found].type != 1 && rooms[found].type != 2)
        {
            printf("Chi co loai phong Don (1) hoac Doi (2). Vui long nhap lai.\n");
            continue;
        }

        break;
    }

    // Input price
    char priceStr[20];
    while (1)
    {
        inputString(priceStr, 20, "Nhap gia phong moi: ");
        if (!isFloatNumber(priceStr))
        {
            printf("Gia phong chi duoc la so! (co the co 1 dau .)\n");
            continue;
        }

        rooms[found].price = atof(priceStr);
        break;
    }

    printf("\nCap nhat phong thanh cong!\n");
}

// Function to change status from available -> under maintainance
void lockRoom(Room rooms[], int n, char roomId[])
{
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, roomId) == 0)
        {
            if (rooms[i].status == 1)
            {
                printf("Phong \"%s\" dang duoc thue, khong the bao tri!\n", roomId);
                return;
            }
            if (rooms[i].status == 2)
            {
                printf("Phong \"%s\" dang trong qua trinh bao tri!\n", roomId);
            }
            rooms[i].status = 2;
            printf("Da khoa thanh cong phong \"%s\" de bao tri!\n", roomId);
            return;
        }
    }
    printf("Khong tim thay ID phong \"%s\".\n", roomId);
}

// Function to change status from under maintainance -> available
void unlockRoom(Room rooms[], int n, char roomId[])
{
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, roomId) == 0)
        {
            if (rooms[i].status == 1)
            {
                printf("Phong \"%s\" dang duoc thue, khong the mo khoa bao tri!\n", roomId);
                return;
            }

            if (rooms[i].status == 0)
            {
                printf("Phong \"%s\" dang o trang thai 'con trong'. Khong can mo khoa!\n", roomId);
                return;
            }

            if (rooms[i].status == 2)
            {
                rooms[i].status = 0;
                printf("Da mo khoa phong \"%s\" de su dung!\n", roomId);
                return;
            }
        }
    }

    printf("Khong tim thay ID phong \"%s\".\n", roomId);
}

// Funtion to search available room by input
void searchByType(Room rooms[], int n)
{
    char typeStr[10];
    int type;
    while (1)
    {
        inputString(typeStr, 10, "Nhap loai phong can tim (1: Don, 2: Doi): ");

        if (!isNumber(typeStr))
        {
            printf("Loai phong chi duoc nhap so!\n");
            continue;
        }

        type = atoi(typeStr);

        if (type != 1 && type != 2)
        {
            printf("Chi tim phong Don (1) hoac Doi (2). Vui long nhap lai.\n");
            continue;
        }
        break;
    }

    printf("\n***** DANH SACH PHONG TRONG LOAI %d *****\n", type);
    int found = 0;

    for (int i = 0; i < n; i++)
    {
        if (rooms[i].type == type && rooms[i].status == 0)
        {
            printf("ID: %s | Loai: %d | Gia: %.2lf | Trang thai: %s\n", rooms[i].roomId, rooms[i].type, rooms[i].price, rooms[i].status == 0 ? "Con trong" : "NaN");
            found = 1;
        }
    }
    if (!found)
    {
        printf("Khong co phong trong nao thuoc loai %d!\n", type);
    }
}

// Function to sort ascending by price
void sortRoomsAscending(Room rooms[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (rooms[i].price > rooms[j].price)
            {
                Room temp = rooms[i];
                rooms[i] = rooms[j];
                rooms[j] = temp;
            }
        }
    }
}

// Function to sort descending by price
void sortRoomsDescending(Room rooms[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (rooms[i].price < rooms[j].price)
            {
                Room temp = rooms[i];
                rooms[i] = rooms[j];
                rooms[j] = temp;
            }
        }
    }
}

// Function to print out rooms list
void showRoomsPaging(Room rooms[], int n)
{
    if (n == 0)
    {
        printf("Danh sach phong rong!\n");
        return;
    }

    // Declare variables to print out the numbers of rooms per page
    int page = 0;
    int perPage = 10;
    int totalPages = (n + perPage - 1) / perPage;
    char option[10];

    while (1)
    {
        int start = page * perPage;
        int end = start + perPage;
        if (end > n)
        {
            end = n;
        }

        printf("\n***** DANH SACH PHONG (Trang %d/%d) *****\n", page + 1, totalPages);

        printf("+--------+-------+---------+----------------+\n");
        printf("| %-6s | %-5s | %-7s | %-14s |\n", "ID", "Loai", "Gia", "Trang thai");
        printf("+--------+-------+---------+----------------+\n");
        for (int i = start; i < end; i++)
        {
            char status[20];
            if (rooms[i].status == 0)
            {
                strcpy(status, "Con trong");
            }
            else if (rooms[i].status == 1)
            {
                strcpy(status, "Dang thue");
            }
            else
            {
                strcpy(status, "Dang bao tri");
            }

            printf("| %-6s | %-5d | %-7.2f | %-14s |\n", rooms[i].roomId, rooms[i].type, rooms[i].price, status);
        }
        printf("+--------+-------+---------+----------------+\n");
        printf("***************************************\n");
        printf("E: Trang tiep | Q: Trang truoc | G: Den trang | F: Thoat\n");
        if (fgets(option, sizeof(option), stdin) == NULL) 
        {
            option[0] = '\0';
        }
        
        option[strcspn(option, "\n")] = 0;

        // Next
        if (option[0] == 'E' || option[0] == 'e')
        {
            if (page < totalPages - 1)
            {
                page++;
            }

            else
            {
                printf("Ban dang o trang cuoi!\n");
            }
        }
        // Back
        else if (option[0] == 'Q' || option[0] == 'q')
        {
            if (page > 0)
            {
                page--;
            }

            else
            {
                printf("Ban dang o trang dau!\n");
            }
        }
        // Go to
        else if (option[0] == 'G' || option[0] == 'g')
        {
            char pageStr[10];
            printf("Nhap so trang muon den: ");
            if (fgets(pageStr, sizeof(pageStr), stdin) == NULL)
            {
                pageStr[0] = '\0';
            }
            pageStr[strcspn(pageStr, "\n")] = 0;

            if (!isNumber(pageStr))
            {
                printf("Chi duoc nhap so!\n");
                continue;
            }

            int target = atoi(pageStr);

            if (target < 1 || target > totalPages)
            {
                printf("Khong co trang %d!\n", target);
            }
            else
            {
                page = target - 1;
            }
        }

        // Exit
        else if (option[0] == 'F' || option[0] == 'f')
        {
            break;
        }
        else
        {
            printf("Lua chon khong hop le!\n");
        }
    }
}

// Function to check customer name is valid or not
int isValidName(char *name)
{
    if (strlen(name) == 0)
    {
        return 0;
    }

    int onlySpaces = 1;

    for (int i = 0; i < (int)strlen(name); i++)
    {
        char c = name[i];

        // Allow blank
        if (c == ' ')
        {
            continue;
        }
        onlySpaces = 0;
        // Allow word only (A-Z, a-z)
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        {
            continue;
        }

        return 0;
    }

    if (onlySpaces)
    {
        return 0;
    }

    return 1;
}

// Function to check in hotel
void checkIn(Room rooms[], Booking bookings[], int n, int *bookingCount)
{
    char roomId[10], cusNameRaw[50], cusName[50], daysStr[10];
    int days;

    printf("\n***** CHECK IN (THUE PHONG) *****\n");

    // Input room ID
    inputString(roomId, 10, "Nhap ID phong muon thue: ");

    int index = -1;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, roomId) == 0)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("Khong tim thay phong \"%s\"!\n", roomId);
        return;
    }

    if (rooms[index].status == 1)
    {
        printf("Phong dang duoc thue, khong the check-in!\n");
        return;
    }

    if (rooms[index].status == 2)
    {
        printf("Phong dang bao tri, khong the check-in!\n");
        return;
    }

    // Input customer name
    while (1)
    {
        inputString(cusNameRaw, sizeof(cusNameRaw), "Nhap ten khach hang: ");

        // Normalize spaces: trim & collapse multi-space to single
        normalizeSpaces(cusName, cusNameRaw);

        if (!isValidName(cusName))
        {
            printf("Ten khong duoc chua so hoac ky tu dac biet, vui long nhap lai!\n");
            continue;
        }

        // copy normalized name into cusNameRaw (or directly use cusName)
        strcpy(cusNameRaw, cusName);

        break;
    }

    // Input renting day
    while (1)
    {
        inputString(daysStr, 10, "Nhap so ngay thue: ");

        if (!isNumber(daysStr))
        {
            printf("So ngay thue chi duoc nhap so!\n");
            continue;
        }

        days = atoi(daysStr);

        if (days <= 0)
        {
            printf("So ngay phai lon hon 0!\n");
            continue;
        }

        if (days < 1 || days > 30)
        {
            printf("Chi duoc thue toi da 30 ngay!\n");
            continue;
        }

        break;
    }

    // Create new booking
    sprintf(bookings[*bookingCount].bookId, "BK%03d", *bookingCount + 1);
    strcpy(bookings[*bookingCount].roomId, roomId);
    strcpy(bookings[*bookingCount].customerName, cusNameRaw);
    bookings[*bookingCount].days = days;
    bookings[*bookingCount].totalCost = rooms[index].price * days;

    rooms[index].status = 1;

    printf("\n+----------------------- THANH CONG ------------------------+\n");
    printf("| %-10s | %-6s | %-15s | %-4s | %-10s |\n", "Ma GD", "Phong", "Khach hang", "Ngay", "Tong tien");
    printf("+------------+--------+-----------------+------+------------+\n");
    printf("| %-10s | %-6s | %-15s | %-4d | %-10.2lf |\n", bookings[*bookingCount].bookId, bookings[*bookingCount].roomId, bookings[*bookingCount].customerName, bookings[*bookingCount].days, bookings[*bookingCount].totalCost);
    printf("+------------+--------+-----------------+------+------------+\n");

    (*bookingCount)++;
}

// Function to find which room is currently rented
int findBookingByRoomId(Booking bookings[], int bookingCount, char roomId[])
{
    for (int i = bookingCount - 1; i >= 0; i--) // search from last to first
    {
        if (strcmp(bookings[i].roomId, roomId) == 0)
        {
            return i;
        }
    }
    return -1;
}

// Function to check out hotel
void checkOut(Room rooms[], Booking bookings[], int n, int bookingCount)
{
    char roomId[10];
    printf("\n---------- CHECK-OUT (TRA PHONG) ----------\n");

    inputString(roomId, 10, "Nhap ID phong muon tra: ");

    int index = -1;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, roomId) == 0)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("Khong tim thay phong \"%s\"!\n", roomId);
        return;
    }

    if (rooms[index].status == 0)
    {
        printf("Phong \"%s\" dang trong. Khong the check-out!\n", roomId);
        return;
    }

    if (rooms[index].status == 2)
    {
        printf("Phong \"%s\" dang bao tri. Khong the check-out!\n", roomId);
        return;
    }

    // Find latest booking of the room
    int bookIndex = findBookingByRoomId(bookings, bookingCount, roomId);

    if (bookIndex == -1)
    {
        printf("Khong tim thay giao dich thue cua phong \"%s\"!\n", roomId);
        return;
    }

    printf("\n+----------------------- THANH CONG -----------------------+\n");
    printf("| %-10s | %-6s | %-15s | %-4s | %-10s |\n", "Ma GD", "Phong", "Khach hang", "Ngay", "Tong tien");
    printf("+------------+--------+-----------------+------+------------+\n");
    printf("| %-10s | %-6s | %-15s | %-4d | %-10.2lf |\n", bookings[bookIndex].bookId, bookings[bookIndex].roomId, bookings[bookIndex].customerName, bookings[bookIndex].days, bookings[bookIndex].totalCost);
    printf("+------------+--------+-----------------+------+------------+\n");

    rooms[index].status = 0;

    printf("\nCheck-out thanh cong! Phong \"%s\" da duoc tra.\n", roomId);
}

// Function to check booking history
void showBookingHistory(Room rooms[], int n, Booking bookings[], int bookingCount)
{
    char roomId[10];
    inputString(roomId, 10, "Nhap ID phong muon xem lich su thue: ");

    // Check if roomId is exist or not
    int roomExists = 0;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(rooms[i].roomId, roomId) == 0)
        {
            roomExists = 1;
            break;
        }
    }

    if (!roomExists)
    {
        printf("Khong tim thay phong \"%s\"!\n", roomId);
        return;
    }

    printf("\n+------------------ LICH SU THUE ------------------+\n");
    printf("| %-10s | %-15s | %-4s | %-10s |\n", "Ma GD", "Khach hang", "Ngay", "Tong tien");
    printf("+------------+-----------------+------+------------+\n");
    int found = 0;
    for (int i = 0; i < bookingCount; i++)
    {
        if (strcmp(bookings[i].roomId, roomId) == 0)
        {
            found = 1;
            printf("| %-10s | %-15s | %-4d | %-10.2lf |\n", bookings[i].bookId, bookings[i].customerName, bookings[i].days, bookings[i].totalCost);
        }
    }

    if (!found)
    {
        printf("|              Khong co lich su thue!              |\n");
    }
    printf("+--------------------------------------------------+\n");
}

// Function to check booking for demo room (with valid names)
void generateDemoBookings(Room rooms[], int n, Booking bookings[], int *bookingCount)
{
    *bookingCount = 0;

    for (int i = 0; i < n; i++)
    {
        if (rooms[i].status == 1) // If renting, create booking
        {
            // Create booking ID
            sprintf(bookings[*bookingCount].bookId, "BK%03d", *bookingCount + 1);
            strcpy(bookings[*bookingCount].roomId, rooms[i].roomId);

            // Create valid demo customer name for example (Khach A, Khach B, Khach C...)
            char name[50];
            int index = *bookingCount;

            if (index < 26)
            {
                // Create valid demo name from A–Z
                sprintf(name, "Khach %c", 'A' + index);
            }
            else
            {
                // After 26 bookings, create AA/BB/CC for example
                char first = 'A' + (index / 26) - 1;
                char second = 'A' + (index % 26);
                sprintf(name, "Khach %c%c", first, second);
            }

            strcpy(bookings[*bookingCount].customerName, name);

            // Demo renting days from 1 -> 30
            bookings[*bookingCount].days = (rand() % 30) + 1;

            bookings[*bookingCount].totalCost = bookings[*bookingCount].days * rooms[i].price;

            (*bookingCount)++;
        }
    }
}

// Main function to use all functions above
int main()
{
    Room rooms[100];
    Booking booking[100];
    int n = 0;
    int mainChoice, managerChoice, guestChoice;
    int bookingCount = 0;

    generateDemoRooms(rooms, &n);
    generateDemoBookings(rooms, n, booking, &bookingCount);

    while (1)
    {
        printf("\n+-----------------------------------------------+\n");
        printf("|              QUAN LY KHACH SAN                |\n");
        printf("+-----------------------------------------------+\n");
        printf("| %-45s |\n", "1. Menu Quan Ly");
        printf("| %-45s |\n", "2. Menu Khach Hang");
        printf("| %-45s |\n", "3. Thoat Chuong Trinh");
        printf("+-----------------------------------------------+\n");
        mainChoice = inputMenuChoice("Nhap lua chon: ");

        // If input = 1, change to manager menu
        if (mainChoice == 1)
        {
            while (1)
            {
                printf("\n+-----------------------------------------------+\n");
                printf("|                  MENU QUAN LY                 |\n");
                printf("+-----------------------------------------------+\n");
                printf("| %-45s |\n", "1. Them phong moi");
                printf("| %-45s |\n", "2. Cap nhat thong tin phong");
                printf("| %-45s |\n", "3. Bao tri phong / mo phong (Lock/Unlock)");
                printf("| %-45s |\n", "4. Tim kiem phong theo loai phong");
                printf("| %-45s |\n", "5. Sap xep danh sach phong (gia tang/giam)");
                printf("| %-45s |\n", "6. Xem lich su thue phong");
                printf("| %-45s |\n", "7. Quay lai menu chinh");
                printf("+-----------------------------------------------+\n");
                managerChoice = inputMenuChoice("Nhap lua chon: ");

                if (managerChoice == 7)
                {
                    break;
                }

                if (managerChoice != 1 && n == 0)
                {
                    printf("\nDanh sach phong dang rong. Hay nhap phong truoc!\n");
                    continue;
                }

                switch (managerChoice)
                {
                case 1:
                    inputRoom(rooms, &n);
                    break;

                case 2:
                {
                    char roomId[10];
                    inputString(roomId, 10, "Nhap ID phong can cap nhat: ");
                    updateRooms(rooms, n, roomId);
                    break;
                }

                case 3:
                {
                    int updateChoice;
                    char roomId[10];
                    while (1)
                    {
                        printf("\n++------------------------------++\n");
                        printf("|          CAP NHAT PHONG        |\n");
                        printf("|--------------------------------|\n");
                        printf("| 1. Khoa phong                  |\n");
                        printf("| 2. Mo khoa phong               |\n");
                        printf("| 3. Quay lai                    |\n");
                        printf("++------------------------------++\n");

                        updateChoice = inputMenuChoice("Nhap lua chon: ");
                        if (updateChoice == 3)
                        {
                            break;
                        }

                        inputString(roomId, 10, "Nhap ID phong: ");
                        if (updateChoice == 1)
                        {
                            lockRoom(rooms, n, roomId);
                        }
                        else if (updateChoice == 2)
                        {
                            unlockRoom(rooms, n, roomId);
                        }
                        else
                        {
                            printf("Lua chon khong hop le!\n");
                        }
                    }
                    break;
                }

                case 4:
                    searchByType(rooms, n);
                    break;

                case 5:
                {
                    int sortChoice;
                    while (1)
                    {
                        printf("\n++------------------------------++\n");
                        printf("|     SAP XEP DANH SACH PHONG    |\n");
                        printf("|--------------------------------|\n");
                        printf("| 1. Gia tang dan                |\n");
                        printf("| 2. Gia giam dan                |\n");
                        printf("| 3. Quay lai                    |\n");
                        printf("++------------------------------++\n");

                        sortChoice = inputMenuChoice("Nhap lua chon: ");

                        if (sortChoice == 1)
                        {
                            sortRoomsAscending(rooms, n);
                            printf("\nDa sap xep tang dan theo gia!\n");
                        }
                        else if (sortChoice == 2)
                        {
                            sortRoomsDescending(rooms, n);
                            printf("\nDa sap xep giam dan theo gia!\n");
                        }
                        else if (sortChoice == 3)
                        {
                            break;
                        }
                        else
                        {
                            printf("Lua chon khong hop le!\n");
                        }
                    }
                    break;
                }

                case 6:
                    showBookingHistory(rooms, n, booking, bookingCount);
                    break;

                default:
                    printf("Lua chon khong hop le!\n");
                }
            }
        }

        // If input = 2, change to customer menu
        else if (mainChoice == 2)
        {
            while (1)
            {
                printf("\n++--------------------------------------------++\n");
                printf("|               MENU KHACH HANG                |\n");
                printf("|----------------------------------------------|\n");
                printf("| 1. Xem danh sach phong                       |\n");
                printf("| 2. Check in/Check out (thue phong/tra phong) |\n");
                printf("| 3. Quay lai menu chinh                       |\n");
                printf("++--------------------------------------------++\n");
                guestChoice = inputMenuChoice("Nhap lua chon: ");

                if (guestChoice == 3)
                {
                    break;
                }

                if (n == 0)
                {
                    printf("\nChua co phong nao! Hay nhap phong truoc\n");
                    break;
                }

                switch (guestChoice)
                {
                case 1:
                    showRoomsPaging(rooms, n);
                    break;

                case 2:
                {
                    int checkChoice;
                    while (1)
                    {
                        printf("\n++--------------------------------++\n");
                        printf("|        CHECK-IN / CHECK-OUT      |\n");
                        printf("|----------------------------------|\n");
                        printf("| 1. Check in                      |\n");
                        printf("| 2. Check out                     |\n");
                        printf("| 3. Quay lai                      |\n");
                        printf("++--------------------------------++\n");

                        checkChoice = inputMenuChoice("Nhap lua chon: ");

                        if (checkChoice == 3)
                        {
                            break;
                        }

                        if (checkChoice == 1)
                        {
                            checkIn(rooms, booking, n, &bookingCount);
                        }
                        else if (checkChoice == 2)
                        {
                            checkOut(rooms, booking, n, bookingCount);
                        }
                        else
                        {
                            printf("Lua chon khong hop le!\n");
                        }
                    }
                    break;
                }

                default:
                    printf("Lua chon khong hop le!\n");
                }
            }
        }

        // If input = 3, quit programme
        else if (mainChoice == 3)
        {
            printf("Thoat chuong trinh!\n");
            break;
        }

        else
        {
            printf("Lua chon khong hop le!\n");
        }
    }

    return 0;
}
