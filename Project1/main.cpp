#include <iostream>
#include <string>
using namespace std;

// ==================== GLOBAL CONSTANTS ====================
const int MAX_HALLS = 10;
const int MAX_MENUS = 3;
const int MAX_SLOTS = 3;
const int MAX_MENU_ITEMS = 6;
const int MAX_BOOKINGS = 100;

const int MIN_YEAR = 2026;
const int MAX_YEAR = 2035;
const double WEEKEND_SURCHARGE = 25000.0;
const double BULK_DISCOUNT_RATE = 0.10;
const int SERVER_PORT = 8080;
const string BOOKINGS_FILE = "bookings.txt";

// ==================== DATA STRUCTURES ====================
struct Hall {
    int id;
    string name;
    string area;
    string hours;
    int capacity;
    double basePrice;
};

struct MenuPackage {
    int id;
    string shortName;
    string name;
    double pricePerGuest;
    string items[MAX_MENU_ITEMS];
};

struct Booking {
    int id;
    string clientName;
    string clientPhone;
    int hallId;
    string hallName;
    int day;
    int month;
    int year;
    int slot;
    string theme;
    string occasion;
    string perks;
    string customRequest;
    string customRequestStatus;
    int guests;
    int menuId;
    double hallBasePrice;
    double cateringCost;
    double weekendSurcharge;
    double discountAmount;
    double totalCost;
};

// ==================== EXTERNAL FUNCTION PROTOTYPES ====================
void initHalls(Hall halls[]);
void initMenus(MenuPackage menus[]);
void loadBookings(Booking bookings[], int& totalBookings, const Hall halls[], const MenuPackage menus[], string filename);
bool saveBookings(const Booking bookings[], int totalBookings, string filename);
void startHttpServer(Hall halls[], MenuPackage menus[], Booking bookings[], int& totalBookings);

// ==================== MAIN ENTRY POINT ====================
int main() {
    cout << fixed;

    Hall halls[MAX_HALLS];
    MenuPackage menus[MAX_MENUS];
    Booking bookings[MAX_BOOKINGS];
    int totalBookings = 0;

    initHalls(halls);
    initMenus(menus);
    loadBookings(bookings, totalBookings, halls, menus, BOOKINGS_FILE);

    startHttpServer(halls, menus, bookings, totalBookings);

    return 0;
}
