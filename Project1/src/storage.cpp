#include <fstream>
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

// ==================== HELPER PROTOTYPES ====================
bool isLeapYear(int year);
int daysInMonth(int month, int year);
bool isValidDate(int day, int month, int year);
int getDayOfWeek(int day, int month, int year);
bool isWeekendDate(int day, int month, int year);
bool isValidPhone(string phone);
string sanitizeText(string text);
string toLowerString(string text);
string toUpperString(string text);
int parseIntSafe(string text, int defaultValue);
double parseDoubleSafe(string text, double defaultValue);
bool isKnownSector(string sector);
int extractSectorNumber(string sector);
int computeSectorMatchScore(string hallSector, string desiredSector);
bool isValidTheme(string theme);
string normalizeTheme(string theme);
string getOccasionPerks(string occasion);
int findHallIndexById(const Hall halls[], int hallId);
int findMenuIndexById(const MenuPackage menus[], int menuId);
int findBookingIndexById(const Booking bookings[], int totalBookings, int bookingId);
string getSlotName(int slot);
string getSlotTimeRange(int slot);
string formatDate(int day, int month, int year);
string formatMoney(double amount);

// ==================== BOOKING SERVICE PROTOTYPES ====================
void initHalls(Hall halls[]);
void initMenus(MenuPackage menus[]);
void seedDefaultBookings(Booking bookings[], int& totalBookings, const Hall halls[], const MenuPackage menus[]);
bool isSlotAvailable(const Booking bookings[], int totalBookings, int hallId, int day, int month, int year, int slot, int ignoreBookingId);
void buildAvailabilityMatrix(const Booking bookings[], int totalBookings, int day, int month, int year, bool bookedSlots[][MAX_SLOTS], int bookingIdMatrix[][MAX_SLOTS], int& availableCount, int& bookedCount);
void rankHallsByFilters(const Hall halls[], const Booking bookings[], int totalBookings, string desiredSector, int guests, double maxBudget, int day, int month, int year, int desiredSlot, int rankedIndices[], int matchScores[], bool exactMatches[]);
bool qualifiesForBulkDiscount(int guests, int hallCapacity);
bool calculateBookingCost(const Hall halls[], const MenuPackage menus[], int hallId, int menuId, int guests, int day, int month, int year, double& hallBasePrice, double& cateringCost, double& weekendSurcharge, double& discountAmount, double& totalCost);
bool validateBookingInput(const Hall halls[], const MenuPackage menus[], const Booking bookings[], int totalBookings, string clientName, string clientPhone, int day, int month, int year, int slot, int hallId, int guests, int menuId, string theme, string occasion, int ignoreBookingId, string& errorMsg);
int getNextBookingId(const Booking bookings[], int totalBookings);
bool addBooking(const Hall halls[], const MenuPackage menus[], Booking bookings[], int& totalBookings, string clientName, string clientPhone, int day, int month, int year, int slot, int hallId, int guests, int menuId, string theme, string occasion, string customRequest, Booking& createdBooking, string& errorMsg);
bool updateBooking(const Hall halls[], const MenuPackage menus[], Booking bookings[], int totalBookings, int bookingId, string clientName, string clientPhone, int day, int month, int year, int slot, int hallId, int guests, int menuId, string theme, string occasion, string customRequest, string requestStatus, Booking& updatedBooking, string& errorMsg);
bool deleteBooking(Booking bookings[], int& totalBookings, int bookingId, string& errorMsg);
int searchAndFilterBookings(const Booking bookings[], int totalBookings, string searchQuery, int hallFilterId, int resultIndices[]);
void sortBookingIndices(const Booking bookings[], int indices[], int count, string sortBy, string order);

// ==================== STORAGE PROTOTYPES ====================
bool saveBookings(const Booking bookings[], int totalBookings, string filename);
void loadBookings(Booking bookings[], int& totalBookings, const Hall halls[], const MenuPackage menus[], string filename);

// ==================== FILE HANDLING ====================
bool saveBookings(const Booking bookings[], int totalBookings, string filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "[Error] Could not open " << filename << " for saving." << endl;
        return false;
    }

    for (int i = 0; i < totalBookings; i++) {
        outFile << "Client ID: " << bookings[i].id << "\n"
            << "Client Name: " << sanitizeText(bookings[i].clientName) << "\n"
            << "Client Phone: " << sanitizeText(bookings[i].clientPhone) << "\n"
            << "Hall ID: " << bookings[i].hallId << "\n"
            << "Hall Name: " << sanitizeText(bookings[i].hallName) << "\n"
            << "Date: " << formatDate(bookings[i].day, bookings[i].month, bookings[i].year) << "\n"
            << "Time Slot: " << getSlotName(bookings[i].slot) << "\n"
            << "Occasion: " << sanitizeText(bookings[i].occasion) << "\n"
            << "Theme: " << sanitizeText(bookings[i].theme) << "\n"
            << "Guests: " << bookings[i].guests << "\n"
            << "Menu ID: " << bookings[i].menuId << "\n"
            << "Perks: " << sanitizeText(bookings[i].perks) << "\n"
            << "Discount Amount: " << (long long)bookings[i].discountAmount << "\n"
            << "Total Cost: " << (long long)bookings[i].totalCost << "\n"
            << "--------------------------------------------------\n";
    }

    outFile.close();
    return true;
}

void loadBookings(Booking bookings[], int& totalBookings, const Hall halls[], const MenuPackage menus[], string filename) {
    totalBookings = 0;
    ifstream inFile(filename);

    if (!inFile.is_open()) {
        seedDefaultBookings(bookings, totalBookings, halls, menus);
        saveBookings(bookings, totalBookings, filename);
        return;
    }

    Booking b;
    bool hasRecord = false;
    string line;

    while (totalBookings < MAX_BOOKINGS) {
        bool gotLine = (bool)getline(inFile, line);
        string clean = gotLine ? sanitizeText(line) : "";

        bool isPartition = gotLine && !clean.empty() && clean[0] == '-';
        size_t colonPos = gotLine ? clean.find(':') : string::npos;
        string key = (colonPos != string::npos) ? sanitizeText(clean.substr(0, colonPos)) : "";
        string val = (colonPos != string::npos) ? sanitizeText(clean.substr(colonPos + 1)) : "";

        bool startsNextClient = gotLine && (key == "Client ID") && hasRecord;

        if (!gotLine || isPartition || startsNextClient) {
            if (hasRecord) {
                int hallIdx = findHallIndexById(halls, b.hallId);
                if (hallIdx != -1) {
                    b.hallName = halls[hallIdx].name;
                }

                if (b.id > 0 && isValidDate(b.day, b.month, b.year) &&
                    hallIdx != -1 && findMenuIndexById(menus, b.menuId) != -1) {
                    calculateBookingCost(halls, menus, b.hallId, b.menuId, b.guests,
                        b.day, b.month, b.year, b.hallBasePrice, b.cateringCost,
                        b.weekendSurcharge, b.discountAmount, b.totalCost);

                    bookings[totalBookings] = b;
                    totalBookings++;
                }
                hasRecord = false;
            }
            if (!gotLine) {
                break;
            }
            if (isPartition) {
                continue;
            }
        }

        if (clean.empty() || colonPos == string::npos) {
            continue;
        }

        if (key == "Client ID") {
            b = Booking();
            b.id = parseIntSafe(val, 0);
            b.hallId = 0;
            b.day = 0;
            b.month = 0;
            b.year = 0;
            b.slot = 0;
            b.guests = 0;
            b.menuId = 0;
            b.theme = "Modern";
            b.customRequestStatus = "None";
            hasRecord = true;
        }
        else if (hasRecord) {
            if (key == "Client Name") b.clientName = val;
            else if (key == "Client Phone") b.clientPhone = val;
            else if (key == "Hall ID") b.hallId = parseIntSafe(val, 0);
            else if (key == "Hall Name") b.hallName = val;
            else if (key == "Date") {
                if (val.length() == 10 && val[2] == '/' && val[5] == '/') {
                    b.day = parseIntSafe(val.substr(0, 2), 0);
                    b.month = parseIntSafe(val.substr(3, 2), 0);
                    b.year = parseIntSafe(val.substr(6, 4), 0);
                }
            }
            else if (key == "Time Slot") {
                string slotStr = toLowerString(val);
                if (slotStr == "morning") b.slot = 1;
                else if (slotStr == "evening") b.slot = 2;
                else if (slotStr == "night") b.slot = 3;
                else b.slot = parseIntSafe(val, 0);
            }
            else if (key == "Occasion") b.occasion = val;
            else if (key == "Theme") b.theme = normalizeTheme(val);
            else if (key == "Guests") b.guests = parseIntSafe(val, 0);
            else if (key == "Menu ID") b.menuId = parseIntSafe(val, 0);
            else if (key == "Perks") b.perks = val;
        }
    }

    inFile.close();
}

