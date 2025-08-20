#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <limits>
#include <ctime>
#include <algorithm>
#include <iomanip>

using namespace std;

// Structure to store service appointment details
struct Appointment {
    string customerUsername;
    string serviceType;
    string appointmentDate;
    string appointmentTime;
    bool isComplete;
};
vector<string> serviceTypes = {"Oil Change", "Tire Replacement", "Brake Inspection", "Engine Check", "Battery Replacement","Inspecting windscreen additive and windscreen condition",
        "Testing steering/suspension components","Examining tire condition","Checking mirrors, seatbelt, lights, and horn operation","Testing antifreeze strength","Inspecting hand brakes, brake calipers",
         "Checking auxiliary drive belts, fuel system and tank","Inspecting timing belt intervals, steering rack gaiters"};

// Functions
void displayMainMenu();
void displayCustomerMenu();
void displayStaffMenu();
void registerUser();
void registerStaff();
bool loginUser(string &loggedInUser, string userType);
void viewServiceRecords(string loggedInUser);
void scheduleServiceAppointment(string loggedInUser);
void cancelServiceAppointment(string loggedInUser);
void updatePersonalInformation(string loggedInUser);
void viewStaffSchedule(string loggedInUser);
void accessVehicleRecords();
void updateServiceRecords();
void markServiceAsComplete();
void clearInputBuffer();
string hashPassword(const string& password);
bool isValidDate(const string& date);
bool isDateConflict(const string& date);
void loadAppointments();
void saveAppointments();
void loadUsers();
void saveUsers();

unordered_map<string, string> customers;
unordered_map<string, string> staff;
vector<Appointment> appointments;

int main() {
    loadUsers();
    loadAppointments();

    int choice;
    string loggedInUser;

    cout << "\n";
    cout << "*** WELCOME TO OUR VEHICLE SERVICE CENTER ***\n";
    cout << "\n";
    do {
        displayMainMenu();
        cin >> choice;
        clearInputBuffer();

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                registerStaff();
                break;
            case 3:
                if (loginUser(loggedInUser, "customer")) {
                    int userChoice;
                    do {
                        displayCustomerMenu();
                        cin >> userChoice;
                        clearInputBuffer(); // To handle incorrect input types
                        switch (userChoice) {
                            case 1:
                                viewServiceRecords(loggedInUser);
                                break;
                            case 2:
                                scheduleServiceAppointment(loggedInUser);
                                break;
                            case 3:
                                cancelServiceAppointment(loggedInUser);
                                break;
                            case 4:
                                updatePersonalInformation(loggedInUser);
                                break;
                            case 5:
                                cout << "LOGGING OUT...\n";
                                break;
                            default:
                                cout << "INVALID CHOICE! PLEASE TRY AGAIN.\n";
                        }
                    } while (userChoice != 5);
                }
                break;
            case 4:
                if (loginUser(loggedInUser, "staff")) {
                    int staffChoice;
                    do {
                        displayStaffMenu();
                        cin >> staffChoice;
                        clearInputBuffer(); // To handle incorrect input types
                        switch (staffChoice) {
                            case 1:
                                viewStaffSchedule(loggedInUser);
                                break;
                            case 2:
                                accessVehicleRecords();
                                break;
                            case 3:
                                updateServiceRecords();
                                break;
                            case 4:
                                markServiceAsComplete();
                                break;
                            case 5:
                                cout << "LOGGING OUT...\n";
                                break;
                            default:
                                cout << "INVALID CHOICE! PLEASE TRY AGAIN.\n";
                        }
                    } while (staffChoice != 5);
                }
                break;
            case 5:
                cout << "THANK YOU FOR USING VEHICLE SERVICE CENTER MANAGEMENT SYSTEM.\n";
                saveUsers();
                saveAppointments();
                break;
            default:
                cout << "INVALID CHOICE! PLEASE TRY AGAIN.\n";
        }
    } while (choice != 5);

    return 0;
}

// Function to display the main menu
void displayMainMenu() {
    cout << "\nMAIN MENU\n";
    cout << "1. Register as a new customer\n";
    cout << "2. Register as a new staff\n";
    cout << "3. Customer login\n";
    cout << "4. Staff login\n";
    cout << "5. Exit\n";
    cout << "Enter your choice:";
}

// Function to display the customer menu
void displayCustomerMenu() {
    cout << "\nCUSTOMER MENU\n";
    cout << "1. View service records\n";
    cout << "2. Schedule a service appointment\n";
    cout << "3. Cancel a service appointment\n";
    cout << "4. Update personal information\n";
    cout << "5. Logout\n";
    cout << "Enter your choice: ";
}

// Function to display the staff menu
void displayStaffMenu() {
    cout << "\nSTAFF MENU\n";
    cout << "1. View schedule\n";
    cout << "2. Access vehicle records\n";
    cout << "3. Update service records\n";
    cout << "4. Mark service as complete\n";
    cout << "5. Logout\n";
    cout << "Enter your choice: ";
}


void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string hashPassword(const string& password) {
    hash<string> hasher;
    return to_string(hasher(password));
}

// Function to load users from file
void loadUsers() {
    ifstream customerFile("customers.txt");
    string line;
    while (getline(customerFile, line)) {
        istringstream iss(line);
        string username, passwordHash;
        iss >> username >> passwordHash;
        customers[username] = passwordHash;
    }
    customerFile.close();

    ifstream staffFile("staff.txt");
    while (getline(staffFile, line)) {
        istringstream iss(line);
        string username, passwordHash;
        iss >> username >> passwordHash;
        staff[username] = passwordHash;
    }
    staffFile.close();
}

// Function to save users to file
void saveUsers() {
    ofstream customerFile("customers.txt");
    for (const auto& user : customers) {
        customerFile << user.first << " " << user.second << "\n";
    }
    customerFile.close();

    ofstream staffFile("staff.txt");
    for (const auto& user : staff) {
        staffFile << user.first << " " << user.second << "\n";
    }
    staffFile.close();
}

// Function to load appointments from file
void loadAppointments() {
    ifstream appointmentFile("appointments.txt");
    string line;
    while (getline(appointmentFile, line)) {
        istringstream iss(line);
        Appointment appointment;
        string isCompleteStr;
        iss >> appointment.customerUsername >> appointment.serviceType >> appointment.appointmentDate >> appointment.appointmentTime >> isCompleteStr;
        appointment.isComplete = (isCompleteStr == "1");  // Assuming "1" means complete, "0" means pending
        appointments.push_back(appointment);
    }
    appointmentFile.close();
}
// Function to save appointments to file
void saveAppointments() {
    ofstream appointmentFile("appointments.txt");
    for (const auto& appointment : appointments) {
        appointmentFile << appointment.customerUsername << " "
                        << appointment.serviceType << " "
                        << appointment.appointmentDate << " "
                        << appointment.appointmentTime << " "
                        << (appointment.isComplete ? "1" : "0") << "\n";  // Save status as "1" for complete, "0" for pending
    }
    appointmentFile.close();
}

// Function for user registration (customer)
void registerUser() {
    string username, password, confirmPassword;

    cout << "REGISTER NEW CUSTOMER\n";

    // Getting user inputs
    cout << "Enter username: ";
    getline(cin, username);
    while (customers.find(username) != customers.end()) {
        cout << "Username already exists! Please choose another username: ";
        getline(cin, username);
    }

    cout << "Enter password: ";
    getline(cin, password);
    cout << "Confirm password: ";
    getline(cin, confirmPassword);

    // Password verification
    while (password != confirmPassword) {
        cout << "Passwords do not match! Please re-enter your password: ";
        getline(cin, confirmPassword);
    }

    string passwordHash = hashPassword(password);

    // Storing user details
    customers[username] = passwordHash;
    cout << "Customer profile created successfully!\n";
}

// Function for user registration (staff)
void registerStaff() {
    string username, password, confirmPassword;
    cout << "REGISTER NEW STAFF\n";

    // Getting user inputs
    cout << "Enter username: ";
    getline(cin, username);
    while (staff.find(username) != staff.end()) {
        cout << "Username already exists! Please choose another username: ";
        getline(cin, username);
    }

    cout << "Enter password: ";
    getline(cin, password);
    cout << "Confirm password: ";
    getline(cin, confirmPassword);

    // Password verification
    while (password != confirmPassword) {
        cout << "Passwords do not match! Please re-enter your password: ";
getline(cin, confirmPassword);
    }

    string passwordHash = hashPassword(password);

    // Storing staff details
    staff[username] = passwordHash;
    cout << "Staff profile created successfully!\n";

}

// Function for user login
bool loginUser(string &loggedInUser, string userType) {
    string username, password;
    unordered_map<string, string>& userMap = (userType == "customer") ? customers : staff;
    cout << "LOGIN (" << userType << ")\n";
    cout << "Enter username: ";
    getline(cin, username);
    cout << "Enter password: ";
    getline(cin, password);

    string passwordHash = hashPassword(password);

    if (userMap.find(username) != userMap.end() && userMap[username] == passwordHash) {
        loggedInUser = username;
        cout << "Login successful!\n";
        return true;
    } else {
        cout << "Invalid username or password. Please try again.\n";
        return false;
    }
}

// Function to view service records for a customer
void viewServiceRecords(string loggedInUser) {
    cout << "SERVICE RECORDS FOR " << loggedInUser << "\n";
    for (const auto& appointment : appointments) {
        if (appointment.customerUsername == loggedInUser) {
            string status = appointment.isComplete ? "Complete" : "Pending";
            cout << "Service: " << appointment.serviceType
                 << ", Date: " << appointment.appointmentDate
                 << ", Time: " << appointment.appointmentTime
                 << ", Status: " << status << "\n";
        }
    }
}


bool isValidDate(const string& date) {
    if (date.size() != 10) return false;
    if (date[4] != '-' || date[7] != '-') return false;

    string yearStr = date.substr(0, 4);
    string monthStr = date.substr(5, 2);
    string dayStr = date.substr(8, 2);

    if (!all_of(yearStr.begin(), yearStr.end(), ::isdigit) ||
        !all_of(monthStr.begin(), monthStr.end(), ::isdigit) ||
        !all_of(dayStr.begin(), dayStr.end(), ::isdigit)) {
        return false;
    }

    int year = stoi(yearStr);
    int month = stoi(monthStr);
    int day = stoi(dayStr);

    if (month < 1 || month > 12) return false;

    vector<int> daysInMonth = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Check for leap year
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        daysInMonth[1] = 29; // February has 29 days in a leap year
    }

    if (day < 1 || day > daysInMonth[month - 1]) return false;

    return true;
}

bool isDateConflict(const string& date) {
    for (const auto& appointment : appointments) {
        if (appointment.appointmentDate == date) return true;
    }
    return false;
}

// Function to schedule a service appointment
bool isValidTime(const string& time) {
    if (time.size() != 5) return false;
    if (time[2] != ':') return false;
    string hour = time.substr(0, 2);
    string minute = time.substr(3, 2);
    if (!all_of(hour.begin(), hour.end(), ::isdigit) || !all_of(minute.begin(), minute.end(), ::isdigit)) {
        return false;
    }
    int hourInt = stoi(hour);
    int minuteInt = stoi(minute);
    return hourInt >= 0 && hourInt <= 23 && minuteInt >= 0 && minuteInt <= 59;
}

void scheduleServiceAppointment(string loggedInUser) {
    cout << "SCHEDULE A SERVICE APPOINTMENT\n";

    cout << "Available service types:\n";
    for (int i = 0; i < serviceTypes.size(); ++i) {
        cout << i + 1 << ". " << serviceTypes[i] << "\n";
    }

    int serviceChoice;
    cout << "Enter the number corresponding to the service type: ";
    cin >> serviceChoice;
    clearInputBuffer();

    while (serviceChoice < 1 || serviceChoice > serviceTypes.size()) {
        cout << "Invalid choice! Please select a valid service type: ";
        cin >> serviceChoice;
        clearInputBuffer();
    }

    string serviceType = serviceTypes[serviceChoice - 1];
    string appointmentDate;
    cout << "Enter appointment date (yyyy-mm-dd): ";
    getline(cin, appointmentDate);

    while (!isValidDate(appointmentDate) || isDateConflict(appointmentDate)) {
        if (!isValidDate(appointmentDate)) {
            cout << "Invalid date format. Please enter date in yyyy-mm-dd format: ";
        } else {
            cout << "The date is already booked. Please choose another date: ";
        }
        getline(cin, appointmentDate);
    }

    string appointmentTime;
    cout << "Enter appointment time (HH:mm): ";
    getline(cin, appointmentTime);

    while (!isValidTime(appointmentTime)) {
        cout << "Invalid time format. Please enter time in HH:mm format (24-hour format): ";
        getline(cin, appointmentTime);
    }

    appointments.push_back({loggedInUser, serviceType, appointmentDate, appointmentTime});
    cout << "Appointment scheduled successfully for " << appointmentDate << " at " << appointmentTime << "\n";
}

// Function to cancel a service appointment
void cancelServiceAppointment(string loggedInUser) {
    string appointmentDate;
    cout << "CANCEL A SERVICE APPOINTMENT\n";
    cout << "Enter appointment date to cancel (yyyy-mm-dd): ";
    getline(cin, appointmentDate);

    auto it = remove_if(appointments.begin(), appointments.end(), [&](const Appointment& appointment) {
        return appointment.customerUsername == loggedInUser && appointment.appointmentDate == appointmentDate;
    });

    if (it != appointments.end()) {
        appointments.erase(it, appointments.end());
        cout << "Appointment on " << appointmentDate << " cancelled successfully.\n";
    } else {
        cout << "No appointment found on the specified date.\n";
    }
}

// Function to update personal information
void updatePersonalInformation(string loggedInUser) {
    string newContactDetails;
    cout << "UPDATE PERSONAL INFORMATION\n";
    cout << "Enter new contact details: ";
    getline(cin, newContactDetails);


    customers[loggedInUser] = hashPassword(customers[loggedInUser] + newContactDetails);
    cout << "Contact details updated successfully.\n";
}

// Function to view the staff's schedule
void viewStaffSchedule(string loggedInUser) {
    cout << "STAFF SCHEDULE FOR " << loggedInUser << "\n";
    for (const auto& appointment : appointments) {
        cout << "Customer: " << appointment.customerUsername << ", Service: " << appointment.serviceType
             << ", Date: " << appointment.appointmentDate << ", Time: " << appointment.appointmentTime << "\n";
    }
}
// Function to access vehicle records
void accessVehicleRecords() {
    cout << "ACCESS VEHICLE RECORDS\n";
    cout << "1. Search by vehicle registration number\n";
    cout << "2. Search by service date\n";
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;
    clearInputBuffer();

    if (choice == 1) {
        string regNumber;
        cout << "Enter vehicle registration number: ";
        getline(cin, regNumber);

        // Assuming vehicleRecords is accessible here
        unordered_map<string, vector<string>> vehicleRecords = {
            {"WP0907", {"Oil Change on 2022-05-10"}},
            {"CP8767", {"Engine Check on 2022-09-22"}},
            {"SG5666", {"Inspecting windscreen additive and windscreen condition on 2023-06-19"}},
            {"UP8938", {"Inspecting brake pads 2023-08-03"}},
            {"SP0987", {"Testing steering/suspension components on 2023-09-10", "Tire Replacement on 2023-09-15"}},
            {"WP1243", {"Brake Inspection on 2023-10-01", "Examining tire condition"}},
            {"UP7574", {"Checking mirrors, seatbelt, lights, and horn operation on 2023-10-19"}},
            {"CP3399", {"Oil Change on 2023-10-20", "Engine Check on 2023-11-02"}},
            {"NWP3404", {"Testing antifreeze strength 2023-11-10"}},
            {"MP9383", {"Inspecting hand brakes, brake calipers on 2023-05-20", "Engine Check on 2024-01-22"}},
            {"NCP3994", {"Checking auxiliary drive belts, fuel system and tank on 2024-02-10"}},
            {"WP9999", {"Inspecting timing belt intervals, steering rack gaiters on 2024-05-20"}}
        };

        if (vehicleRecords.find(regNumber) != vehicleRecords.end()) {
            cout << "Service history for vehicle " << regNumber << ":\n";
            for (const auto& record : vehicleRecords[regNumber]) {
                cout << record << "\n";
            }
        } else {
            cout << "No records found for vehicle " << regNumber << "\n";
        }
    } else if (choice == 2) {
        string date;
        cout << "Enter service date (yyyy-mm-dd): ";
        getline(cin, date);

        // Search through the appointments vector
        bool found = false;
        for (const auto& appointment : appointments) {
            if (appointment.appointmentDate == date) {
                cout << "Service for date " << date << ":\n";
                cout << "Customer: " << appointment.customerUsername << ", Service: " << appointment.serviceType << "\n";
                found = true;
            }
        }
        if (!found) {
            cout << "No records found for the date " << date << "\n";
        }
    } else {
        cout << "Invalid choice\n";
    }
}


// Function to update service records
void updateServiceRecords() {
    cout << "UPDATE SERVICE RECORDS\n";
    cout << "1. Update by vehicle registration number\n";
    cout << "2. Update by service date\n";
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;
    clearInputBuffer();

    if (choice == 1) {
        string regNumber, serviceDetails;
        cout << "Enter vehicle registration number: ";
        getline(cin, regNumber);
        cout << "Enter service details: ";
        getline(cin, serviceDetails);

        // Assuming vehicleRecords is a global or accessible data structure
        unordered_map<string, vector<string>> vehicleRecords;
        // Update records in vehicleRecords
        vehicleRecords[regNumber].push_back(serviceDetails);

        cout << "Service record for vehicle " << regNumber << " updated with details: " << serviceDetails << "\n";
    } else if (choice == 2) {
        string date, serviceDetails;
        cout << "Enter service date (yyyy-mm-dd): ";
        getline(cin, date);
        cout << "Enter service details: ";
        getline(cin, serviceDetails);

        // Find and update appointments
        for (auto& appointment : appointments) {
            if (appointment.appointmentDate == date) {
                // Updating service details (assuming serviceType is used for description here)
                appointment.serviceType = serviceDetails;
                cout << "Service record for date " << date << " updated with details: " << serviceDetails << "\n";
            }
        }
    } else {
        cout << "Invalid choice\n";
    }
}

// Function to mark service as complete
void markServiceAsComplete() {
    cout << "MARK SERVICE AS COMPLETE\n";
    cout << "1. Mark by service date\n";
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;
    clearInputBuffer();

    if (choice == 1) {
        string date;
        cout << "Enter service date (yyyy-mm-dd): ";
        getline(cin, date);

        bool found = false;
        for (auto& appointment : appointments) {
            if (appointment.appointmentDate == date && !appointment.isComplete) {
                appointment.isComplete = true;
                found = true;
                cout << "Service on " << date << " marked as complete.\n";
            }
        }

        if (!found) {
            cout << "No pending service found for the date " << date << "\n";
        }
    } else {
        cout << "Invalid choice\n";
    }
}
