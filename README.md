# Smart Parking Management System (C++)

## Compile

```bash
g++ smart_parking.cpp -o smart_parking
```

## Run

### Linux/macOS

```bash
./smart_parking
```

### Windows

```bash
smart_parking.exe
```

## Default Tariffs

| Vehicle Type | Rate          |
| ------------ | ------------- |
| Motorcycle   | 500 RWF/hour  |
| Car          | 1000 RWF/hour |
| Truck        | 2000 RWF/hour |

## Application Overview

The Smart Parking Management System is a console-based C++ application that manages parking slots, vehicle parking sessions, fee calculation, and parking reports in memory.

### Features

1. Configure Parking Slots
2. Register Vehicle Entry
3. Handle Vehicle Exit and Payment
4. Update Parking Tariffs
5. View Available Slots
6. View Parked Vehicles
7. View Vehicle History
8. View Daily Revenue
9. View Current Tariffs
10. Export Vehicle History to TXT and CSV

## How to Use

Enter the number corresponding to the desired menu option and follow the prompts displayed on the screen.

## Additional Information

* Entry and exit date/time are automatically captured from the system clock.
* Parking fees are charged per hour.
* Partial hours are rounded up to the next full hour.

### Examples

* 15 minutes → 1 hour charged
* 1 hour 20 minutes → 2 hours charged
* 2 hours 45 minutes → 3 hours charged

## Exported Reports

Vehicle history can be exported to:

* `vehicle_history.txt`
* `vehicle_history.csv`

The files are automatically created in the same folder where the program is executed.
