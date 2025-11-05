#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Property {
    int id;
    string address;
    double price;
    int size;
    int rooms;
    string type;
    string additionalField;
    bool reserved;
};

struct User {
    string firstName;
    string lastName;
    string username;
    string password;
    string profileType; 
};

vector<Property> properties;
vector<User> users;
User currentUser;
bool loggedIn = false;

int getNextPropertyID() {
    int maxID = 0;
    for (const auto& property : properties) {
        if (property.id > maxID) {
            maxID = property.id;
        }
    }
    return maxID + 1;
}

void saveUsers() {
    ofstream outFile("users.txt");
    for (const auto& user : users) {
        outFile << user.firstName << "|" << user.lastName << "|" << user.username << "|"
                << user.password << "|" << user.profileType << endl;
    }
}

void saveProperties() {
    ofstream file("properties.txt");
    for (const auto& property : properties) {
        file << property.id << "\n"
             << property.address << "\n"
             << property.price << "\n"
             << property.size << "\n"
             << property.rooms << "\n"
             << property.type << "\n"
             << property.additionalField << "\n"
             << (property.reserved ? "true" : "false") << "\n";
    }
}

void loadProperties() {
    ifstream inFile("properties.txt");
    if (!inFile) {
        cout << "Error: Unable to open properties file." << endl;
        return;
    }

    properties.clear();
    string line;
    while (getline(inFile, line)) {
        Property property;
        property.id = stoi(line); 

        getline(inFile, property.address); 
        getline(inFile, line); 
        property.price = stoi(line);

        getline(inFile, line); 
        property.size = stoi(line);

        getline(inFile, line); 
        property.rooms = stoi(line);

        getline(inFile, property.type); 

        getline(inFile, line); 
        property.additionalField = line;

        getline(inFile, line); 
        property.reserved = (line == "true");

        properties.push_back(property);
    }
}


void loadUsers() {
    ifstream inFile("users.txt");
    users.clear();
    string line;
    while (getline(inFile, line)) {
        stringstream ss(line);
        User user;
        getline(ss, user.firstName, '|');
        getline(ss, user.lastName, '|');
        getline(ss, user.username, '|');
        getline(ss, user.password, '|');
        getline(ss, user.profileType, '|');
        users.push_back(user);
    }
}

void showOpeningMenu();
void showCustomerMenu();
void showAgentMenu();

void registerUser() {
    User newUser;
    cout << "Enter First Name: ";
    cin >> newUser.firstName;
    cout << "Enter Last Name: ";
    cin >> newUser.lastName;
    cout << "Enter Username: ";
    cin >> newUser.username;
    cout << "Enter Password: ";
    cin >> newUser.password;
    cout << "Are you registering as an Agent or Customer? ";
    cin >> newUser.profileType;

    users.push_back(newUser);
    saveUsers();

    cout << "Registration successful! Returning to the main menu.\n";
}

void loginUser() {
    string username, password;
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    for (const auto& user : users) {
        if (user.username == username && user.password == password) {
            currentUser = user;
            loggedIn = true;
            cout << "Login successful! Welcome, " << currentUser.firstName << ".\n";
            if (currentUser.profileType == "Customer") {
                showCustomerMenu();
            } else if (currentUser.profileType == "Agent") {
                showAgentMenu();
            }
            return;
        }
    }
    cout << "Invalid username or password. Returning to the main menu.\n";
}

void showOpeningMenu() {
    while (true) {
        cout << "1. Register\n"
             << "2. Login\n"
             << "3. Exit\n"
             << "Enter Number Choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                if (loggedIn) return;
                break;
            case 3:
                cout << "Exiting program. Goodbye!\n";
                exit(0);
            default:
                cout << "Invalid Input\n";
        }
    }
}

void viewProperties() {
    double maxPrice = 0;
    int maxSize = 0;
    string propertyType;

    cout << "Enter Maximum Price (Enter 0 to skip): ";
    cin >> maxPrice;
    cout << "Enter Property Type (house/condo/commercial) (Enter to skip): ";
    cin.ignore();
    getline(cin, propertyType);
    cout << "Enter Maximum Property Size (Enter 0 to skip): ";
    cin >> maxSize;

    for (const auto& property : properties) {
        if ((maxPrice == 0 || property.price <= maxPrice) &&
            (propertyType.empty() || property.type == propertyType) &&
            (maxSize == 0 || property.size <= maxSize)) {
            cout << "ID: " << property.id << "\n"
                 << "Address: " << property.address << "\n"
                 << "Price: $" << property.price << "\n"
                 << "Size (sqft.): " << property.size << "\n"
                 << "Number of Rooms: " << property.rooms << "\n"
                 << "Type: " << property.type << "\n";
            if (property.type == "house") {
                cout << "Backyard Size (sqft.): " << property.additionalField << "\n";
            } else if (property.type == "condo") {
                cout << "Condo Number: " << property.additionalField << "\n";
            } else if (property.type == "commercial") {
                cout << "Parking Size (sqft.): " << property.additionalField << "\n";
            }
            cout << "Reserved: " << (property.reserved ? "Yes" : "No") << "\n\n";
        }
    }
}

void reserveProperty() {
    int propertyID;
    cout << "Enter Property ID to Reserve: ";
    cin >> propertyID;

    for (auto& property : properties) {
        if (property.id == propertyID) {
            if (property.reserved) {
                cout << "This property is already reserved.\n";
                return;
            }
            property.reserved = true;
            saveProperties();
            cout << "Property reserved successfully!\n";
            return;
        }
    }
    cout << "Property not found.\n";
}

void disengageProperty() {
    int propertyID;
    cout << "Enter Property ID to Disengage: ";
    cin >> propertyID;

    for (auto& property : properties) {
        if (property.id == propertyID) {
            if (!property.reserved) {
                cout << "This property is not reserved.\n";
                return;
            }
            property.reserved = false;
            saveProperties();
            cout << "Property disengaged successfully!\n";
            return;
        }
    }
    cout << "Property not found.\n";
}

void manageCustomerProfile() {
    cout << "Enter New First Name (Enter to skip): ";
    string newFirstName;
    cin.ignore();
    getline(cin, newFirstName);

    cout << "Enter New Last Name (Enter to skip): ";
    string newLastName;
    getline(cin, newLastName);

    cout << "Enter New Username (Enter to skip): ";
    string newUsername;
    getline(cin, newUsername);

    cout << "Enter Password (Enter to skip): ";
    string newPassword;
    getline(cin, newPassword);

    if (!newFirstName.empty()) currentUser.firstName = newFirstName;
    if (!newLastName.empty()) currentUser.lastName = newLastName;
    if (!newUsername.empty()) currentUser.username = newUsername;
    if (!newPassword.empty()) currentUser.password = newPassword;

    for (auto& user : users) {
        if (user.username == currentUser.username) {
            user = currentUser;
            saveUsers();
            cout << "Profile updated successfully!\n";
            return;
        }
    }
}

void showCustomerMenu() {
    while (true) {
        cout << "Welcome " << currentUser.firstName << "\n"
             << "1. View Properties\n"
             << "2. Reserve Property\n"
             << "3. Disengage Property\n"
             << "4. Manage Profile\n"
             << "5. Logout\n"
             << "Enter Number Choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                viewProperties();
                break;
            case 2:
                reserveProperty();
                break;
            case 3:
                disengageProperty();
                break;
            case 4:
                manageCustomerProfile();
                break;
            case 5:
                loggedIn = false;
                return;
            default:
                cout << "Invalid Input\n";
        }
    }
}

void addProperty() {
    Property newProperty;

    cout << "Enter Address: ";
    cin.ignore();
    getline(cin, newProperty.address);

    cout << "Enter Price ($): ";
    cin >> newProperty.price;

    cout << "Enter Size (sqft.): ";
    cin >> newProperty.size;

    cout << "Enter Number of Rooms: ";
    cin >> newProperty.rooms;

    cout << "Enter Type (house/condo/commercial): ";
    cin.ignore();
    getline(cin, newProperty.type);

    if (newProperty.type == "house") {
        cout << "Enter Backyard Size (sqft.): ";
        cin >> newProperty.additionalField;
    } else if (newProperty.type == "condo") {
        cout << "Enter Condo Number: ";
        cin >> newProperty.additionalField;
    } else if (newProperty.type == "commercial") {
        cout << "Enter Parking Size (sqft.): ";
        cin >> newProperty.additionalField;
    } else {
        cout << "Invalid property type.\n";
        return;
    }

    int maxID = 0;
    for (const auto& property : properties) {
        if (property.id > maxID) maxID = property.id;
    }
    newProperty.id = maxID + 1;
    newProperty.reserved = false;

    properties.push_back(newProperty);
    saveProperties();
    cout << "Property added successfully!\n";
}

void editProperty() {
    int propertyID;
    cout << "Enter Property ID to Edit: ";
    cin >> propertyID;

    for (auto& property : properties) {
        if (property.id == propertyID) {
            cout << "Editing Property ID: " << propertyID << "\n";
            cout << "Enter New Address (Enter to skip): ";
            string newAddress;
            cin.ignore();
            getline(cin, newAddress);

            cout << "Enter New Price ($) (Enter 0 to skip): ";
            double newPrice;
            cin >> newPrice;

            cout << "Enter New Size (sqft.) (Enter 0 to skip): ";
            int newSize;
            cin >> newSize;

            cout << "Enter New Number of Rooms (Enter 0 to skip): ";
            int newRooms;
            cin >> newRooms;

            cout << "Enter New Additional Field (Enter 0 to skip): ";
            int newField;
            cin >> newField;

            if (!newAddress.empty()) property.address = newAddress;
            if (newPrice > 0) property.price = newPrice;
            if (newSize > 0) property.size = newSize;
            if (newRooms > 0) property.rooms = newRooms;
            if (newField > 0) property.additionalField = newField;

            saveProperties();
            cout << "Property updated successfully!\n";
            return;
        }
    }
    cout << "Property not found.\n";
}

void removeProperty() {
    int propertyID;
    cout << "Enter Property ID to Remove: ";
    cin >> propertyID;

    for (auto it = properties.begin(); it != properties.end(); ++it) {
        if (it->id == propertyID) {
            properties.erase(it);
            saveProperties();
            cout << "Property removed successfully!\n";
            return;
        }
    }
    cout << "Property not found.\n";
}

void manageAgentProfile() {
    cout << "Enter New First Name (Enter to skip): ";
    string newFirstName;
    cin.ignore();
    getline(cin, newFirstName);

    cout << "Enter New Last Name (Enter to skip): ";
    string newLastName;
    getline(cin, newLastName);

    cout << "Enter New Username (Enter to skip): ";
    string newUsername;
    getline(cin, newUsername);

    cout << "Enter Password (Enter to skip): ";
    string newPassword;
    getline(cin, newPassword);

    if (!newFirstName.empty()) currentUser.firstName = newFirstName;
    if (!newLastName.empty()) currentUser.lastName = newLastName;
    if (!newUsername.empty()) currentUser.username = newUsername;
    if (!newPassword.empty()) currentUser.password = newPassword;

    for (auto& user : users) {
        if (user.username == currentUser.username) {
            user = currentUser;
            saveUsers();
            cout << "Profile updated successfully!\n";
            return;
        }
    }
}

void showAgentMenu() {
    while (true) {
        cout << "Welcome " << currentUser.firstName << "\n"
             << "1. View Properties\n"
             << "2. Edit Property\n"
             << "3. Add Property\n"
             << "4. Remove Property\n"
             << "5. Manage Profile\n"
             << "6. Logout\n"
             << "Enter Number Choice: ";
        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                viewProperties();
                break;
            case 2:
                editProperty();
                break;
            case 3:
                addProperty();
                break;
            case 4:
                removeProperty();
                break;
            case 5:
                manageAgentProfile();
                break;
            case 6:
                loggedIn = false;
                return;
            default:
                cout << "Invalid Input\n";
        }
    }
}


int main() {
    loadProperties();
    loadUsers();

    cout << "Welcome to the Real Estate Management System\n";
    showOpeningMenu();

    return 0;
}
