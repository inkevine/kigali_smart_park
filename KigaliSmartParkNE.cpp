#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <ctime>
#include <fstream>

using namespace std;

/*
=========================================================
KIGALI SMART PARKING MANAGEMENT SYSTEM
=========================================================

This is an in-memory C++ console-based parking system.

Main Features:
1. Configure parking slots
2. Register vehicle entry
3. Track parking duration
4. Calculate parking fees
5. Handle vehicle exit
6. Update parking tariffs
7. Generate reports

Important Safety Features:
- Invalid input is rejected
- Future parking date/time is not allowed
- Duplicate slot IDs are blocked
- A vehicle cannot park twice at the same time
- Old completed transactions are not affected by new tariff updates
=========================================================
*/

// Maximum number of times a user can retry wrong input of choice
const int MAX_INPUT_ATTEMPTS = 3;

// ================= ENUMS =================

// Represents vehicle categories supported by the system
enum class VehicleType {
    MOTORCYCLE,
    CAR,
    TRUCK,
    INVALID
};

// Represents whether a parking slot is free or already used
enum class SlotStatus {
    AVAILABLE,
    OCCUPIED
};

// ================= DATE AND TIME STRUCT =================

// Stores date and time information
struct DateTime {
    int year;
    int month;
    int day;

    // Time is stored as minutes from midnight
    // Example: 09:00 = 540
    int minutes;
};

// ================= HELPER FUNCTIONS =================

// Converts text to uppercase
string toUpper(string text) {
    transform(text.begin(), text.end(), text.begin(), ::toupper);
    return text;
}

// Converts VehicleType enum into readable text
string vehicleTypeToString(VehicleType type) {
    switch (type) {
        case VehicleType::MOTORCYCLE:
            return "Motorcycle";
        case VehicleType::CAR:
            return "Car";
        case VehicleType::TRUCK:
            return "Truck";
        default:
            return "Invalid";
    }
}

// Converts user input string into VehicleType enum
VehicleType stringToVehicleType(string input) {
    input = toUpper(input);

    if (input == "MOTORCYCLE") return VehicleType::MOTORCYCLE;
    if (input == "CAR") return VehicleType::CAR;
    if (input == "TRUCK") return VehicleType::TRUCK;

    return VehicleType::INVALID;
}

// Validates names like zone names
// Allowed: letters, spaces, hyphens
// Rejected: numbers and special characters
bool isValidNameLikeText(const string& text) {
    if (text.empty()) return false;

    for (char c : text) {
        if (!isalpha(c) && c != ' ' && c != '-') {
            return false;
        }
    }

    return true;
}

// Validates parking slot ID
// Allowed: letters, numbers, hyphens
bool isValidSlotId(const string& id) {
    if (id.empty()) return false;

    for (char c : id) {
        if (!isalnum(c) && c != '-') {
            return false;
        }
    }

    return true;
}

// Validates vehicle plate number
// Allowed: letters, numbers, hyphens
bool isValidPlate(const string& plate) {
    if (plate.empty()) return false;

    for (char c : plate) {
        if (!isalnum(c) && c != '-') {
            return false;
        }
    }

    return true;
}

// Reads text input with limited attempts
// This prevents endless input loops
bool readLineLimited(const string& message, string& value) {
    for (int attempt = 1; attempt <= MAX_INPUT_ATTEMPTS; attempt++) {
        cout << message;
        getline(cin, value);

        if (!value.empty()) {
            return true;
        }

        cout << "Input cannot be empty(Try between 1 to 10 or 0 to exit). Attempt "
             << attempt << " of " << MAX_INPUT_ATTEMPTS << ".\n";
    }

    cout << "Too many invalid attempts. Operation cancelled.\n";
    return false;
}

// Reads integer input with limited attempts
// This also prevents endless input loops
bool readIntLimited(const string& message, int& value) {
    for (int attempt = 1; attempt <= MAX_INPUT_ATTEMPTS; attempt++) {
        cout << message;
        cin >> value;

        if (!cin.fail()) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return true;
        }

        cout << "Invalid number (Choice is from 1 to 10 or 0 to exit). Attempt "
             << attempt << " of " << MAX_INPUT_ATTEMPTS << ".\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "Too many invalid attempts. Operation cancelled.\n";
    return false;
}

// Checks whether a date is real
bool isValidDate(int year, int month, int day) {
    if (year < 2000 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;

    tm date = {};
    date.tm_year = year - 1900;
    date.tm_mon = month - 1;
    date.tm_mday = day;

    mktime(&date);

    return date.tm_year == year - 1900 &&
           date.tm_mon == month - 1 &&
           date.tm_mday == day;
}

// Parses date from YYYY-MM-DD format
bool parseDate(const string& text, int& year, int& month, int& day) {
    char dash1, dash2;
    stringstream ss(text);

    ss >> year >> dash1 >> month >> dash2 >> day;

    if (ss.fail() || dash1 != '-' || dash2 != '-') {
        return false;
    }

    return isValidDate(year, month, day);
}

// Gets current computer date and time
DateTime getCurrentDateTime() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);

    DateTime current;
    current.year = local->tm_year + 1900;
    current.month = local->tm_mon + 1;
    current.day = local->tm_mday;
    current.minutes = local->tm_hour * 60 + local->tm_min;

    return current;
}

// Compares two date/time values
// Returns positive if first date is later than second date
int compareDateTime(const DateTime& a, const DateTime& b) {
    if (a.year != b.year) return a.year - b.year;
    if (a.month != b.month) return a.month - b.month;
    if (a.day != b.day) return a.day - b.day;
    return a.minutes - b.minutes;
}


// Calculates minutes between entry and exit
int minutesBetween(DateTime start, DateTime end) {
    tm startTm = {};
    startTm.tm_year = start.year - 1900;
    startTm.tm_mon = start.month - 1;
    startTm.tm_mday = start.day;
    startTm.tm_hour = start.minutes / 60;
    startTm.tm_min = start.minutes % 60;

    tm endTm = {};
    endTm.tm_year = end.year - 1900;
    endTm.tm_mon = end.month - 1;
    endTm.tm_mday = end.day;
    endTm.tm_hour = end.minutes / 60;
    endTm.tm_min = end.minutes % 60;

    time_t startTime = mktime(&startTm);
    time_t endTime = mktime(&endTm);

    return (int)(difftime(endTime, startTime) / 60);
}

// Formats DateTime nicely for reports
string formatDateTime(const DateTime& dt) {
    stringstream ss;

    ss << dt.year << "-";
    if (dt.month < 10) ss << "0";
    ss << dt.month << "-";
    if (dt.day < 10) ss << "0";
    ss << dt.day << " ";

    int hour = dt.minutes / 60;
    int minute = dt.minutes % 60;

    if (hour < 10) ss << "0";
    ss << hour << ":";
    if (minute < 10) ss << "0";
    ss << minute;

    return ss.str();
}

// ================= PARKING SLOT CLASS =================

class ParkingSlot {
private:
    string slotId;
    VehicleType supportedType;
    string zone;
    SlotStatus status;

public:
    ParkingSlot() {}

    ParkingSlot(string id, VehicleType type, string z) {
        slotId = id;
        supportedType = type;
        zone = z;
        status = SlotStatus::AVAILABLE;
    }

    string getSlotId() const { return slotId; }
    VehicleType getSupportedType() const { return supportedType; }
    string getZone() const { return zone; }
    SlotStatus getStatus() const { return status; }

    void occupy() {
        status = SlotStatus::OCCUPIED;
    }

    void release() {
        status = SlotStatus::AVAILABLE;
    }
};

// ================= ACTIVE PARKING CLASS =================

class ActiveParking {
public:
    string plateNumber;
    VehicleType vehicleType;
    DateTime entryDateTime;
    string slotId;

    ActiveParking() {}

    ActiveParking(string plate, VehicleType type, DateTime entry, string slot) {
        plateNumber = plate;
        vehicleType = type;
        entryDateTime = entry;
        slotId = slot;
    }
};

// ================= TRANSACTION HISTORY CLASS =================

class ParkingTransaction {
public:
    string plateNumber;
    VehicleType vehicleType;
    string slotId;
    DateTime entryDateTime;
    DateTime exitDateTime;
    int chargedHours;
    double rateUsed;
    double totalFee;

    ParkingTransaction(
        string plate,
        VehicleType type,
        string slot,
        DateTime entry,
        DateTime exit,
        int hours,
        double rate,
        double fee
    ) {
        plateNumber = plate;
        vehicleType = type;
        slotId = slot;
        entryDateTime = entry;
        exitDateTime = exit;
        chargedHours = hours;
        rateUsed = rate;
        totalFee = fee;
    }
};

// ================= MAIN SYSTEM CLASS =================

class SmartParkingSystem {
private:
    unordered_map<string, ParkingSlot> slots;
    unordered_map<string, ActiveParking> activeVehicles;
    vector<ParkingTransaction> history;
    unordered_map<int, double> tariffs;

public:
    SmartParkingSystem() {
        tariffs[(int)VehicleType::MOTORCYCLE] = 500;
        tariffs[(int)VehicleType::CAR] = 1000;
        tariffs[(int)VehicleType::TRUCK] = 2000;
    }

    void configureSlot() {
        string slotId;

        if (!readLineLimited("Enter Slot ID: ", slotId)) return;

        slotId = toUpper(slotId);

        if (!isValidSlotId(slotId)) {
            cout << "Invalid Slot ID. Use letters, numbers, and hyphens only.\n";
            return;
        }

        if (slots.find(slotId) != slots.end()) {
            cout << "Duplicate Slot ID. Slot already exists.\n";
            return;
        }

        string typeInput;
        if (!readLineLimited("Enter supported vehicle type (Motorcycle/Car/Truck): ", typeInput)) return;

        VehicleType type = stringToVehicleType(typeInput);

        if (type == VehicleType::INVALID) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        string zone;
        if (!readLineLimited("Enter zone name: ", zone)) return;

        if (!isValidNameLikeText(zone)) {
            cout << "Invalid zone. Use letters, spaces, or hyphens only.\n";
            return;
        }

        slots[slotId] = ParkingSlot(slotId, type, zone);

        cout << "Parking slot configured successfully.\n";
    }

    void registerVehicleEntry() {
        if (slots.empty()) {
            cout << "No parking slots configured yet.\n";
            return;
        }

        string plate;
        if (!readLineLimited("Enter vehicle plate number: ", plate)) return;

        plate = toUpper(plate);

        if (!isValidPlate(plate)) {
            cout << "Invalid plate number.\n";
            return;
        }

        if (activeVehicles.find(plate) != activeVehicles.end()) {
            cout << "This vehicle is already parked.\n";
            return;
        }

        string typeInput;
        if (!readLineLimited("Enter vehicle type (Motorcycle/Car/Truck): ", typeInput)) return;

        VehicleType type = stringToVehicleType(typeInput);

        if (type == VehicleType::INVALID) {
            cout << "Invalid vehicle type.\n";
            return;
        }

      DateTime entryDateTime = getCurrentDateTime();

        string allocatedSlot = "";

        for (auto& pair : slots) {
            ParkingSlot& slot = pair.second;

            if (slot.getSupportedType() == type &&
                slot.getStatus() == SlotStatus::AVAILABLE) {
                allocatedSlot = slot.getSlotId();
                slot.occupy();
                break;
            }
        }

        if (allocatedSlot.empty()) {
            cout << "No suitable parking slot available.\n";
            return;
        }

        activeVehicles[plate] = ActiveParking(plate, type, entryDateTime, allocatedSlot);

        cout << "Vehicle parked successfully.\n";
        cout << "Allocated Slot: " << allocatedSlot << "\n";
    }

    void handleVehicleExit() {
        string plate;

        if (!readLineLimited("Enter vehicle plate number: ", plate)) return;

        plate = toUpper(plate);

        if (activeVehicles.find(plate) == activeVehicles.end()) {
            cout << "This vehicle is not currently parked.\n";
            return;
        }

        ActiveParking active = activeVehicles[plate];

        DateTime exitDateTime = getCurrentDateTime();

        int durationMinutes = minutesBetween(active.entryDateTime, exitDateTime);

        if (durationMinutes <= 0) {
            cout << "Exit date/time must be after entry date/time.\n";
            return;
        }

        int chargedHours = (int)ceil(durationMinutes / 60.0);
        double rate = tariffs[(int)active.vehicleType];
        double totalFee = chargedHours * rate;

        slots[active.slotId].release();
        activeVehicles.erase(plate);

        history.push_back(
            ParkingTransaction(
                active.plateNumber,
                active.vehicleType,
                active.slotId,
                active.entryDateTime,
                exitDateTime,
                chargedHours,
                rate,
                totalFee
            )
        );

        cout << fixed << setprecision(2);
        cout << "\nVehicle exited successfully.\n";
        cout << "Entry: " << formatDateTime(active.entryDateTime) << "\n";
        cout << "Exit: " << formatDateTime(exitDateTime) << "\n";
        cout << "Duration: " << durationMinutes << " minutes\n";
        cout << "Charged Hours: " << chargedHours << "\n";
        cout << "Rate Used: " << rate << " RWF/hour\n";
        cout << "Total Fee: " << totalFee << " RWF\n";
    }

    void updateTariff() {
        string typeInput;

        if (!readLineLimited("Enter vehicle type to update price: ", typeInput)) return;

        VehicleType type = stringToVehicleType(typeInput);

        if (type == VehicleType::INVALID) {
            cout << "Invalid vehicle type.\n";
            return;
        }

        int newRate;

        if (!readIntLimited("Enter new hourly price: ", newRate)) return;

        if (newRate <= 0) {
            cout << "Price must be greater than zero.\n";
            return;
        }

        tariffs[(int)type] = newRate;

        cout << "Tariff updated successfully.\n";
    }

    void showAvailableSlots() {
        cout << "\nAVAILABLE SLOTS\n";

        bool found = false;

        for (auto& pair : slots) {
            ParkingSlot slot = pair.second;

            if (slot.getStatus() == SlotStatus::AVAILABLE) {
                found = true;

                cout << "Slot ID: " << slot.getSlotId()
                     << " | Type: " << vehicleTypeToString(slot.getSupportedType())
                     << " | Zone: " << slot.getZone() << "\n";
            }
        }

        if (!found) {
            cout << "No available slots.\n";
        }
    }

    void showParkedVehicles() {
        cout << "\nCURRENTLY PARKED VEHICLES\n";

        if (activeVehicles.empty()) {
            cout << "No vehicles currently parked.\n";
            return;
        }

        for (auto& pair : activeVehicles) {
            ActiveParking vehicle = pair.second;

            cout << "Plate: " << vehicle.plateNumber
                 << " | Type: " << vehicleTypeToString(vehicle.vehicleType)
                 << " | Slot: " << vehicle.slotId
                 << " | Entry: " << formatDateTime(vehicle.entryDateTime) << "\n";
        }
    }

    void showVehicleHistory() {
        cout << "\nVEHICLE HISTORY\n";

        if (history.empty()) {
            cout << "No completed parking transactions.\n";
            return;
        }

        for (ParkingTransaction record : history) {
            cout << fixed << setprecision(2);

            cout << "Plate: " << record.plateNumber
                 << " | Type: " << vehicleTypeToString(record.vehicleType)
                 << " | Slot: " << record.slotId
                 << " | Entry: " << formatDateTime(record.entryDateTime)
                 << " | Exit: " << formatDateTime(record.exitDateTime)
                 << " | Hours: " << record.chargedHours
                 << " | Rate Used: " << record.rateUsed
                 << " | Fee: " << record.totalFee << " RWF\n";
        }
    }

        void exportVehicleHistory() {
        if (history.empty()) {
            cout << "No completed parking transactions to export.\n";
            return;
        }

        ofstream txtFile("vehicle_history.txt");
        ofstream csvFile("vehicle_history.csv");

        if (!txtFile.is_open() || !csvFile.is_open()) {
            cout << "Error creating export files.\n";
            return;
        }

        txtFile << "VEHICLE HISTORY\n";
        txtFile << "====================================================\n";

        csvFile << "Plate,Type,Slot,Entry,Exit,Hours,Rate Used,Fee\n";

        for (ParkingTransaction record : history) {
            txtFile << fixed << setprecision(2);
            txtFile << "Plate: " << record.plateNumber
                    << " | Type: " << vehicleTypeToString(record.vehicleType)
                    << " | Slot: " << record.slotId
                    << " | Entry: " << formatDateTime(record.entryDateTime)
                    << " | Exit: " << formatDateTime(record.exitDateTime)
                    << " | Hours: " << record.chargedHours
                    << " | Rate Used: " << record.rateUsed
                    << " | Fee: " << record.totalFee << " RWF\n";

            csvFile << record.plateNumber << ","
                    << vehicleTypeToString(record.vehicleType) << ","
                    << record.slotId << ","
                    << formatDateTime(record.entryDateTime) << ","
                    << formatDateTime(record.exitDateTime) << ","
                    << record.chargedHours << ","
                    << record.rateUsed << ","
                    << record.totalFee << "\n";
        }

        txtFile.close();
        csvFile.close();

        cout << "Vehicle history exported successfully.\n";
        cout << "Files created: vehicle_history.txt and vehicle_history.csv\n";
    }

    void showDailyRevenue() {
        double total = 0;

        for (ParkingTransaction record : history) {
            total += record.totalFee;
        }

        cout << fixed << setprecision(2);
        cout << "\nDaily Revenue: " << total << " RWF\n";
    }

    void showTariffs() {
        cout << "\nCURRENT PARKING TARIFFS\n";
        cout << "Motorcycle: " << tariffs[(int)VehicleType::MOTORCYCLE] << " RWF/hour\n";
        cout << "Car: " << tariffs[(int)VehicleType::CAR] << " RWF/hour\n";
        cout << "Truck: " << tariffs[(int)VehicleType::TRUCK] << " RWF/hour\n";
    }
};

// ================= MAIN MENU =================

int main() {
    SmartParkingSystem system;
    int choice;

    do {
        cout << "\n===== KIGALI SMART PARKING MANAGEMENT SYSTEM =====\n";
        cout << "1. Configure Parking Slot\n";
        cout << "2. Register Vehicle Entry\n";
        cout << "3. Handle Vehicle Exit and Payment\n";
        cout << "4. Update Parking Tariff\n";
        cout << "5. View Available Slots\n";
        cout << "6. View Parked Vehicles\n";
        cout << "7. View Vehicle History\n";
        cout << "8. View Daily Revenue\n";
        cout << "9. View Current Tariffs\n";
        cout << "10. Export Vehicle History to TXT and CSV\n";
        cout << "0. Exit\n";

        if (!readIntLimited("Choose option (1-10): ", choice)) {
            cout << "Program stopped because of repeated invalid menu input.\n";
            break;
        }

        switch (choice) {
            case 1:
                system.configureSlot();
                break;
            case 2:
                system.registerVehicleEntry();
                break;
            case 3:
                system.handleVehicleExit();
                break;
            case 4:
                system.updateTariff();
                break;
            case 5:
                system.showAvailableSlots();
                break;
            case 6:
                system.showParkedVehicles();
                break;
            case 7:
                system.showVehicleHistory();
                break;
            case 8:
                system.showDailyRevenue();
                break;
            case 9:
                system.showTariffs();
                break;
            case 10:
                system.exportVehicleHistory();
                break;
            case 0:
                cout << "Exiting system. Goodbye.\n";
                break;
            default:
                cout << "Invalid menu option.\n";
        }

    } while (choice != 0);

    return 0;
}
