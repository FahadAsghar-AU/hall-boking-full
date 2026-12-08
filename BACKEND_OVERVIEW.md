# Backend Architecture Overview (`Project1/`)

This document provides a detailed overview of `Project1/main.cpp` and the 5 implementation files inside `Project1/src/`, including each file's purpose, main focus point, and complete list of functions.

---

## 1. `Project1/main.cpp`
- **What it does:** Serves as the entry point of the C++ backend application.
- **Main Focus Point:** Application bootstrap—allocating the in-memory arrays (`halls`, `menus`, `bookings`), initializing venue and catering data, loading saved reservations from `bookings.txt`, and immediately launching the HTTP server on port `8080`.
- **Functions:**
  - `main()` — Configures `cout << fixed`, initializes `halls[MAX_HALLS]` and `menus[MAX_MENUS]`, loads `bookings[MAX_BOOKINGS]` via `loadBookings()`, and calls `startHttpServer()`.

---

## 2. `Project1/src/helpers.cpp`
- **What it does:** Provides reusable utility functions for date math, phone/text validation, safe number parsing, Islamabad sector scoring, theme/occasion perks, array lookups, and display formatting.
- **Main Focus Point:** Input sanitization, validation, and domain-specific helper calculations shared across all other backend modules.
- **Functions:**
  - **Date & Phone Validation:**
    - `isLeapYear(int year)` — Checks leap-year rules for February day counts.
    - `daysInMonth(int month, int year)` — Returns the number of days in a given month/year.
    - `isValidDate(int day, int month, int year)` — Validates dates within `2026`–`2035`.
    - `getDayOfWeek(int day, int month, int year)` — Computes day of week (`0` = Sunday to `6` = Saturday).
    - `isWeekendDate(int day, int month, int year)` — Returns `true` for Saturday or Sunday.
    - `isValidPhone(string phone)` — Validates 10–15 digit phone numbers (optional leading `+`).
  - **String & Parsing Helpers:**
    - `sanitizeText(string text)` — Trims whitespace, replaces `|` with spaces, and strips `\r`/`\n`.
    - `toLowerString(string text)` / `toUpperString(string text)` — Case-conversion helpers.
    - `parseIntSafe(string text, int defaultValue)` — Safely parses integers without throwing exceptions.
    - `parseDoubleSafe(string text, double defaultValue)` — Safely parses decimals without throwing exceptions.
  - **Sector, Theme & Occasion Helpers:**
    - `isKnownSector(string sector)` — Validates Islamabad sector format (e.g., `F-7`, `E-11`).
    - `extractSectorNumber(string sector)` — Extracts the numeric part after `-`.
    - `computeSectorMatchScore(string hallSector, string desiredSector)` — Scores sector similarity (up to `45` points).
    - `isValidTheme(string theme)` — Checks for `"modern"`, `"floral"`, or `"royal"`.
    - `normalizeTheme(string theme)` — Returns canonical `"Modern"`, `"Floral"`, or `"Royal"`.
    - `getOccasionPerks(string occasion)` — Maps occasion names to complimentary perks.
  - **Lookup & Formatting:**
    - `findHallIndexById(const Hall halls[], int hallId)` — Finds a hall's array index by ID.
    - `findMenuIndexById(const MenuPackage menus[], int menuId)` — Finds a menu's array index by ID.
    - `findBookingIndexById(const Booking bookings[], int totalBookings, int bookingId)` — Finds a booking's array index by ID.
    - `getSlotName(int slot)` — Maps `1`/`2`/`3` to `"Morning"`, `"Evening"`, `"Night"`.
    - `getSlotTimeRange(int slot)` — Maps `1`/`2`/`3` to time range strings.
    - `formatDate(int day, int month, int year)` — Formats as `DD/MM/YYYY`.
    - `formatMoney(double amount)` — Formats currency as `Rs. X,XXX`.

---

## 3. `Project1/src/booking_service.cpp`
- **What it does:** Implements all core business logic, venue/menu initialization, slot availability checking, weighted hall ranking, cost calculation, and booking CRUD operations.
- **Main Focus Point:** Domain rules and data manipulation—deciding which halls match best, preventing double-bookings, calculating surcharges/discounts, and managing the `bookings[]` array.
- **Functions:**
  - **Initialization & Seeding:**
    - `initHalls(Hall halls[])` — Populates the 10 Islamabad halls across 7 sectors.
    - `initMenus(MenuPackage menus[])` — Populates the 3 catering menu packages (6 items each).
    - `seedDefaultBookings(...)` — Seeds 2 default reservations (`#101`, `#102`) when `bookings.txt` does not exist.
  - **Availability, Search & Ranking:**
    - `isSlotAvailable(...)` — Checks if a `(hallId, day, month, year, slot)` is free (optionally ignoring an ID during updates).
    - `buildAvailabilityMatrix(...)` — Builds the `10 × 3` availability and booking-ID matrices for a date.
    - `rankHallsByFilters(...)` — Scores all 10 halls (Sector `45`, Capacity `25`, Budget `20`, Slot `15`) and sorts them with Bubble Sort.
  - **Pricing, Validation & CRUD:**
    - `qualifiesForBulkDiscount(int guests, int hallCapacity)` — Checks if `guests > 80%` of capacity.
    - `calculateBookingCost(...)` — Computes base rent, catering, weekend surcharge (`Rs. 25,000`), 10% bulk discount, and total cost.
    - `validateBookingInput(...)` — Validates all booking fields and slot availability before saving.
    - `getNextBookingId(...)` — Generates the next sequential booking ID (starting at `101`).
    - `addBooking(...)` — Validates, creates, appends, and saves a new booking.
    - `updateBooking(...)` — Validates, updates an existing booking, recalculates costs, and saves.
    - `deleteBooking(...)` — Removes a booking by ID, shifts the array, and saves.
    - `searchAndFilterBookings(...)` — Filters bookings by hall ID and substring query (ID, name, phone, occasion).
    - `sortBookingIndices(...)` — Sorts booking indices using Bubble Sort by `cost`, `date`, or `id`.

---

## 4. `Project1/src/storage.cpp`
- **What it does:** Handles reading from and writing to the persistent text file (`bookings.txt`).
- **Main Focus Point:** File I/O persistence—serializing `Booking` structs into labeled multi-line `Key: Value` client blocks separated by `--------------------------------------------------` partition lines (excluding `customRequest` and `customRequestStatus` from file storage) and reconstructing them on startup.
- **Functions:**
  - `saveBookings(const Booking bookings[], int totalBookings, string filename)` — Writes all bookings to `bookings.txt` as 14 labeled `Key: Value` lines per client block (`Client ID` through `Total Cost`) followed by `--------------------------------------------------`.
  - `loadBookings(...)` — Loads `Key: Value` client blocks from `bookings.txt` on startup, validates dates/IDs, recalculates costs, or triggers `seedDefaultBookings()` if the file is missing.

---

## 5. `Project1/src/json_utils.cpp`
- **What it does:** Parses incoming JSON request bodies and serializes C++ structs/arrays into JSON response strings without external JSON libraries.
- **Main Focus Point:** Data translation between C++ structs and JSON strings for the HTTP API.
- **Functions:**
  - **JSON Parsing & Escaping:**
    - `escapeJson(string text)` — Escapes special characters (`"`, `\`, `\n`, `\r`, `\t`) for valid JSON.
    - `findJsonKeyValuePos(string body, string key)` — Finds the value position for a given JSON key.
    - `extractJsonString(string body, string key)` — Extracts a string value from a JSON body.
    - `extractJsonInt(string body, string key, int defaultValue)` — Extracts an integer value from a JSON body.
  - **JSON Serialization:**
    - `hallsToJson(const Hall halls[])` — Serializes all 10 halls.
    - `hallSearchResultsToJson(...)` — Runs `rankHallsByFilters()` and serializes ranked results + slot availability.
    - `menusToJson(const MenuPackage menus[])` — Serializes surcharge/discount rules and all 3 menus.
    - `availabilityToJson(...)` — Serializes the `10 × 3` slot availability matrix for a date.
    - `bookingToJson(...)` — Serializes a single `Booking` with hall/menu/billing details.
    - `bookingsListToJson(...)` — Serializes filtered/sorted bookings with `count`, `totalBookings`, and `totalAmount`.

---

## 6. `Project1/src/http_server.cpp`
- **What it does:** Configures and runs the `httplib::Server` on port `8080`, serving the static frontend and handling all `/api/*` REST endpoints.
- **Main Focus Point:** HTTP routing, CORS headers, request parameter extraction, and dispatching to `booking_service`, `json_utils`, and `storage`.
- **Functions:**
  - `setCorsHeaders(httplib::Response& res)` — Attaches `Access-Control-Allow-*` headers to responses.
  - `startHttpServer(...)` — Mounts the `frontend/` directory at `/`, registers all 13 routes (`OPTIONS .*`, `GET /api/health`, `GET /api/halls`, `GET /api/halls/search`, `GET /api/menus`, `GET /api/availability`, `POST /api/calculate-cost`, `GET /api/bookings`, `GET /api/bookings/:id`, `POST /api/bookings`, `PUT /api/bookings/:id`, `PATCH /api/bookings/:id/request`, `DELETE /api/bookings/:id`), and starts listening on `0.0.0.0:8080`.
