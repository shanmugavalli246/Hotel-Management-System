
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

struct Room {
    int number = 0;
    string type;
    double pricePerNight = 0;
    bool booked = false;
};

struct Booking {
    string guestName;
    string phone;
    int roomNumber = 0;
    string checkIn;
    int nights = 0;
};

class Hotel {
private:
    vector<Room> rooms;
    vector<Booking> bookings;

    int findRoom(int number) const {
        for (int i = 0; i < (int)rooms.size(); i++) {
            if (rooms[i].number == number)
                return i;
        }
        return -1;
    }

    bool validDate(const string& date) const {
        if (date.size() != 10 ||
            date[4] != '-' || date[7] != '-')
            return false;

        for (int i = 0; i < 10; i++) {
            if (i == 4 || i == 7) continue;
            if (!isdigit((unsigned char)date[i]))
                return false;
        }

        int year = stoi(date.substr(0, 4));
        int month = stoi(date.substr(5, 2));
        int day = stoi(date.substr(8, 2));

        if (year < 1 || month < 1 || month > 12)
            return false;

        int days[] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        bool leap = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

        if (leap) days[1] = 29;

        return day >= 1 && day <= days[month - 1];
    }

public:
    bool load(const string& roomsFile,
              const string& bookingsFile) {
        rooms.clear();
        bookings.clear();

        ifstream roomIn(roomsFile);
        if (!roomIn) return false;

        string line;

        while (getline(roomIn, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string number, type, price, status;

            getline(ss, number, ',');
            getline(ss, type, ',');
            getline(ss, price, ',');
            getline(ss, status);

            try {
                Room r;
                r.number = stoi(number);
                r.type = type;
                r.pricePerNight = stod(price);
                r.booked = (status == "booked");

                rooms.push_back(r);
            }
            catch (...) {
                continue;
            }
        }
        roomIn.close();

        ifstream bookingIn(bookingsFile);
        if (!bookingIn) return false;

        while (getline(bookingIn, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string room, name, phone, date, nights;

            getline(ss, room, ',');
            getline(ss, name, ',');
            getline(ss, phone, ',');
            getline(ss, date, ',');
            getline(ss, nights);

            try {
                Booking b;
                b.roomNumber = stoi(room);
                b.guestName = name;
                b.phone = phone;
                b.checkIn = date;
                b.nights = stoi(nights);

                int index = findRoom(b.roomNumber);

                if (index != -1 && b.nights > 0 &&
                    validDate(b.checkIn)) {
                    bookings.push_back(b);
                    rooms[index].booked = true;
                }
            }
            catch (...) {
                continue;
            }
        }

        bookingIn.close();
        return true;
    }

    bool save(const string& roomsFile,
              const string& bookingsFile) const {
        ofstream roomOut(roomsFile);
        if (!roomOut) return false;

        for (const Room& r : rooms) {
            roomOut << r.number << ","
                    << r.type << ","
                    << r.pricePerNight << ","
                    << (r.booked ? "booked" : "free")
                    << "\n";
        }
        roomOut.close();

        ofstream bookingOut(bookingsFile);
        if (!bookingOut) return false;

        for (const Booking& b : bookings) {
            bookingOut << b.roomNumber << ","
                       << b.guestName << ","
                       << b.phone << ","
                       << b.checkIn << ","
                       << b.nights << "\n";
        }
        bookingOut.close();

        return true;
    }

    void showFreeRooms() const {
        cout << "\n--- Available Rooms ---\n";

        int count = 0;

        for (const Room& r : rooms) {
            if (!r.booked) {
                cout << "Room: " << r.number
                     << " | Type: " << r.type
                     << " | Price: Rs. "
                     << fixed << setprecision(0)
                     << r.pricePerNight << "/night\n";
                count++;
            }
        }

        cout << "Available rooms: " << count << "\n";
    }

    void bookRoom() {
        int number, nights;
        string name, phone, date;

        cout << "\nEnter room number: ";
        if (!(cin >> number)) {
            cout << "Invalid room number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        int index = findRoom(number);

        if (index == -1) {
            cout << "No such room.\n";
            return;
        }

        if (rooms[index].booked) {
            cout << "Room is already booked until check-out.\n";
            return;
        }

        cout << "Guest name: ";
        getline(cin, name);

        if (name.empty() || name.find(',') != string::npos) {
            cout << "Invalid guest name.\n";
            return;
        }

        cout << "Phone number: ";
        getline(cin, phone);

        if (phone.size() != 10) {
            cout << "Phone number must contain 10 digits.\n";
            return;
        }

        for (char c : phone) {
            if (!isdigit((unsigned char)c)) {
                cout << "Invalid phone number.\n";
                return;
            }
        }

        cout << "Check-in date (YYYY-MM-DD): ";
        getline(cin, date);

        if (!validDate(date)) {
            cout << "Invalid date. Use YYYY-MM-DD.\n";
            return;
        }

        cout << "Number of nights: ";
        if (!(cin >> nights)) {
            cout << "Invalid number of nights.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (nights < 1) {
            cout << "Nights must be at least 1.\n";
            return;
        }

        Booking b;
        b.roomNumber = number;
        b.guestName = name;
        b.phone = phone;
        b.checkIn = date;
        b.nights = nights;

        bookings.push_back(b);
        rooms[index].booked = true;

        if (save("rooms.txt", "bookings.txt")) {
            cout << "Room booked successfully!\n";
        } else {
            cout << "Error saving booking files.\n";
        }
    }

    void checkOut() {
        int number;

        cout << "\nEnter room number for check-out: ";

        if (!(cin >> number)) {
            cout << "Invalid room number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        for (int i = 0; i < (int)bookings.size(); i++) {
            if (bookings[i].roomNumber == number) {
                int index = findRoom(number);

                double bill =
                    bookings[i].nights * rooms[index].pricePerNight;

                cout << "\n--- Guest Bill ---\n";
                cout << "Guest: " << bookings[i].guestName << "\n";
                cout << "Room: " << number << "\n";
                cout << "Nights: " << bookings[i].nights << "\n";
                cout << "Price per night: Rs. "
                     << fixed << setprecision(0)
                     << rooms[index].pricePerNight << "\n";
                cout << "Total Bill: Rs. " << bill << "\n";

                rooms[index].booked = false;
                bookings.erase(bookings.begin() + i);

                if (save("rooms.txt", "bookings.txt"))
                    cout << "Check-out completed successfully.\n";
                else
                    cout << "Error saving files.\n";

                return;
            }
        }

        cout << "No booking found for this room.\n";
    }

    void listBookings() const {
        cout << "\n--- Current Bookings ---\n";

        if (bookings.empty()) {
            cout << "No current bookings!\n";
            return;
        }

        for (const Booking& b : bookings) {
            cout << "Room: " << b.roomNumber
                 << " | Guest: " << b.guestName
                 << " | Phone: " << b.phone
                 << " | Check-in: " << b.checkIn
                 << " | Nights: " << b.nights << "\n";
        }

        cout << "Total bookings: " << bookings.size() << "\n";
    }
};

int main() {
    Hotel hotel;

    if (!hotel.load("rooms.txt", "bookings.txt")) {
        cout << "Error: Could not load rooms.txt or bookings.txt.\n";
        cout << "Place both data files next to the program.\n";
        return 1;
    }

    int choice = 0;

    do {
        cout << "\n===== Hotel Management System =====\n";
        cout << "1. Show available rooms\n";
        cout << "2. Book a room\n";
        cout << "3. Check-out and bill\n";
        cout << "4. List bookings\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid choice. Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                hotel.showFreeRooms();
                break;

            case 2:
                hotel.bookRoom();
                break;

            case 3:
                hotel.checkOut();
                break;

            case 4:
                hotel.listBookings();
                break;

            case 5:
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
