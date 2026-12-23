
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>
#include <limits>
#include <ctime>
using namespace std;

class Room {
public:
    int number;
    string type;
    double price;
    bool booked;

    Room(int n, string t, double p) {
        number = n;
        type = t;
        price = p;
        booked = false;
    }
};

class Booking {
public:
    string guestName;
    string phone;
    int roomNumber;
    string checkInDate;
    int nights;
};

// Global data
vector<Room> rooms;
vector<Booking> bookings;

// Remove spaces at the beginning and end
string trim(string s) {
    size_t start = s.find_first_not_of(" \t");
    if (start == string::npos) return "";

    size_t end = s.find_last_not_of(" \t");
    return s.substr(start, end - start + 1);
}

// Guest name validation
bool validName(string name) {
    name = trim(name);

    if (name.empty()) return false;

    for (char c : name) {
        if (!isalpha((unsigned char)c) && c != ' ')
            return false;
    }
    return true;
}

// Phone validation
bool validPhone(string phone) {
    if (phone.length() != 10) return false;

    for (char c : phone) {
        if (!isdigit((unsigned char)c))
            return false;
    }
    return true;
}


bool validDate(string date) {
    if (date.length() != 10 ||
        date[2] != '-' || date[5] != '-')
        return false;

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)date[i]))
            return false;
    }

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (year < 1 || month < 1 || month > 12)
        return false;

    int days[] = {31,28,31,30,31,30,
                  31,31,30,31,30,31};

    bool leap = (year % 400 == 0) ||
                (year % 4 == 0 && year % 100 != 0);

    if (leap) days[1] = 29;

    if (day < 1 || day > days[month - 1])
        return false;

    time_t now = time(nullptr);
    tm* today = localtime(&now);

    if (today == nullptr) return false;

    int cy = today->tm_year + 1900;
    int cm = today->tm_mon + 1;
    int cd = today->tm_mday;

    if (year < cy) return false;
    if (year == cy && month < cm) return false;
    if (year == cy && month == cm && day < cd)
        return false;

    return true;
}


// Find room
int findRoom(int number) {
    for (int i = 0; i < (int)rooms.size(); i++) {
        if (rooms[i].number == number)
            return i;
    }
    return -1;
}

// Save room details
void saveRooms() {
    ofstream file("rooms.txt");

    for (const Room& r : rooms) {
        file << r.number << "|"
             << r.type << "|"
             << r.price << "\n";
    }
}

// Save bookings
void saveBookings() {
    ofstream file("bookings.txt");

    for (const Booking& b : bookings) {
        file << b.guestName << "|"
             << b.phone << "|"
             << b.roomNumber << "|"
             << b.checkInDate << "|"
             << b.nights << "\n";
    }
}

// Save all data
void saveData() {
    saveRooms();
    saveBookings();
}

// Load saved data
void loadData() {
    ifstream roomFile("rooms.txt");
    string line;

    if (roomFile) {
        while (getline(roomFile, line)) {
            stringstream ss(line);
            string number, type, price;

            if (getline(ss, number, '|') &&
                getline(ss, type, '|') &&
                getline(ss, price, '|')) {
                try {
                    rooms.emplace_back(
                        stoi(number), type, stod(price)
                    );
                } catch (...) {
                    // Ignore invalid saved room record
                }
            }
        }
    }

    if (rooms.empty()) {
        rooms.emplace_back(101, "Single", 1800);
        rooms.emplace_back(104, "Double", 1800);
        rooms.emplace_back(110, "Single", 2600);
        rooms.emplace_back(207, "Deluxe", 4200);
    }

    ifstream bookingFile("bookings.txt");

    while (getline(bookingFile, line)) {
        stringstream ss(line);
        Booking b;
        string room, nights;

        if (getline(ss, b.guestName, '|') &&
            getline(ss, b.phone, '|') &&
            getline(ss, room, '|') &&
            getline(ss, b.checkInDate, '|') &&
            getline(ss, nights, '|')) {
            try {
                b.roomNumber = stoi(room);
                b.nights = stoi(nights);

                if (findRoom(b.roomNumber) != -1 &&
                    b.nights > 0 &&
                    validName(b.guestName) &&
                    validPhone(b.phone) &&
                    validDate(b.checkInDate)) {
                    bookings.push_back(b);
                }
            } catch (...) {
                // Ignore invalid saved booking
            }
        }
    }

    for (Room& r : rooms) {
        r.booked = false;

        for (const Booking& b : bookings) {
            if (r.number == b.roomNumber)
                r.booked = true;
        }
    }

    saveData();
}

// Show available rooms
void showRooms() {
    cout << "\n--- Available Rooms ---\n";

    bool found = false;

    for (const Room& r : rooms) {
        if (!r.booked) {
            cout << "Room: " << r.number
                 << " | Type: " << r.type
                 << " | Price: Rs." << r.price
                 << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "No rooms available!\n";
}

// Book a room
void bookRoom() {
    int number;

    cout << "Enter room number: ";
    string input;
    getline(cin, input);

    try {
        size_t pos;
        number = stoi(input, &pos);
        if (pos != input.length()) throw 1;
    } catch (...) {
        cout << "Invalid room number!\n";
        return;
    }

    int index = findRoom(number);

    if (index == -1) {
        cout << "Room not found!\n";
        return;
    }

    if (rooms[index].booked) {
        cout << "Room already booked!\n";
        return;
    }

    Booking b;
    b.roomNumber = number;

    while (true) {
        cout << "Guest name: ";
        getline(cin, b.guestName);
        b.guestName = trim(b.guestName);

        if (validName(b.guestName)) break;

        cout << "Invalid name! Use letters and spaces only.\n";
    }

    while (true) {
        cout << "Phone: ";
        getline(cin, b.phone);

        if (validPhone(b.phone)) break;

        cout << "Invalid phone! Enter exactly 10 digits.\n";
    }

    while (true) {
        cout << "Check-in date (DD-MM-YYYY): ";
        getline(cin, b.checkInDate);

        if (validDate(b.checkInDate)) break;

        cout << "Invalid date! Enter a valid DD-MM-YYYY date.\n";
    }

    while (true) {
        cout << "Number of nights: ";
        getline(cin, input);

        try {
            size_t pos;
            long long n = stoll(input, &pos);

            if (pos == input.length() &&
                n > 0 &&
                n <= numeric_limits<int>::max()) {
                b.nights = (int)n;
                break;
            }
        } catch (...) {
        }

        cout << "Invalid number of nights! Enter a positive number.\n";
    }

    bookings.push_back(b);
    rooms[index].booked = true;

    saveData();

    cout << "Room booked successfully!\n";
}

// Checkout and bill
void checkOut() {
    int number;

    cout << "Enter room number: ";
    string input;
    getline(cin, input);

    try {
        size_t pos;
        number = stoi(input, &pos);
        if (pos != input.length()) throw 1;
    } catch (...) {
        cout << "Invalid room number!\n";
        return;
    }

    int bookingIndex = -1;

    for (int i = 0; i < (int)bookings.size(); i++) {
        if (bookings[i].roomNumber == number) {
            bookingIndex = i;
            break;
        }
    }

    if (bookingIndex == -1) {
        cout << "No booking found for this room!\n";
        return;
    }

    int roomIndex = findRoom(number);

    if (roomIndex == -1) {
        cout << "Room not found!\n";
        return;
    }

    double total = rooms[roomIndex].price *
                   bookings[bookingIndex].nights;

    cout << "\n--- HOTEL BILL ---\n";
    cout << "Guest: " << bookings[bookingIndex].guestName << "\n";
    cout << "Room: " << number << "\n";
    cout << "Nights: " << bookings[bookingIndex].nights << "\n";
    cout << "Total: Rs." << total << "\n";
    cout << "----------------------\n";

    bookings.erase(bookings.begin() + bookingIndex);
    rooms[roomIndex].booked = false;

    saveData();

    cout << "Check-out successful!\n";
}

// List current bookings
void listBookings() {
    cout << "\n--- Current Bookings ---\n";

    if (bookings.empty()) {
        cout << "No current bookings!\n";
        return;
    }

    for (const Booking& b : bookings) {
        cout << "Guest: " << b.guestName
             << " | Phone: " << b.phone
             << " | Room: " << b.roomNumber
             << " | Date: " << b.checkInDate
             << " | Nights: " << b.nights
             << "\n";
    }
}

// Main program
int main() {
    loadData();

    int choice;

    do {
        cout << "\n===== HOTEL MANAGEMENT SYSTEM =====\n";
        cout << "1. Show Available Rooms\n";
        cout << "2. Book a Room\n";
        cout << "3. Check Out and Print Bill\n";
        cout << "4. List Current Bookings\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        string input;
        getline(cin, input);

        try {
            size_t pos;
            choice = stoi(input, &pos);

            if (pos != input.length())
                throw 1;
        } catch (...) {
            cout << "Invalid choice! Enter 1 to 5.\n";
            continue;
        }

        switch (choice) {
            case 1:
                showRooms();
                break;

            case 2:
                bookRoom();
                break;

            case 3:
                checkOut();
                break;

            case 4:
                listBookings();
                break;

            case 5:
                saveData();
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice! Enter 1 to 5.\n";
        }

    } while (choice != 5);

    return 0;
}
