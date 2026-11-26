#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Vehicle {
public:
    int id;
    string brand;
    string model;
    double rentPerDay;
    bool isRented;

    Vehicle(int i, string b, string m, double rent) {
        id = i;
        brand = b;
        model = m;
        rentPerDay = rent;
        isRented = false;
    }

    void display() const {
        cout << left << setw(8) << id
             << setw(15) << brand
             << setw(15) << model
             << "Rs. " << setw(12) << rentPerDay
             << (isRented ? "Rented" : "Available") << endl;
    }
};

class RentalSystem {
private:
    vector<Vehicle> vehicles;

public:
    RentalSystem() {
        vehicles.push_back(Vehicle(1, "Toyota", "Innova", 2500));
        vehicles.push_back(Vehicle(2, "Honda", "City", 1800));
        vehicles.push_back(Vehicle(3, "Hyundai", "Creta", 2200));
        vehicles.push_back(Vehicle(4, "Maruti", "Swift", 1200));
        vehicles.push_back(Vehicle(5, "Mahindra", "Thar", 3000));
    }

    void displayVehicles() {
        cout << "\n========== VEHICLE LIST ==========\n";
        cout << left << setw(8) << "ID"
             << setw(15) << "Brand"
             << setw(15) << "Model"
             << setw(18) << "Rent/Day"
             << "Status\n";

        cout << string(70, '-') << endl;

        for (const auto& vehicle : vehicles) {
            vehicle.display();
        }
    }

    void rentVehicle() {
        int id, days;

        displayVehicles();

        cout << "\nEnter Vehicle ID to rent: ";
        cin >> id;

        Vehicle* selected = nullptr;

        for (auto& vehicle : vehicles) {
            if (vehicle.id == id) {
                selected = &vehicle;
                break;
            }
        }

        if (selected == nullptr) {
            cout << "Invalid vehicle ID!\n";
            return;
        }

        if (selected->isRented) {
            cout << "Sorry, this vehicle is already rented.\n";
            return;
        }

        cout << "Enter number of rental days: ";
        cin >> days;

        if (days <= 0) {
            cout << "Rental days must be greater than zero.\n";
            return;
        }

        double total = selected->rentPerDay * days;

        selected->isRented = true;

        cout << "\n========== RENTAL RECEIPT ==========\n";
        cout << "Vehicle: " << selected->brand
             << " " << selected->model << endl;
        cout << "Rental Days: " << days << endl;
        cout << "Rent Per Day: Rs. "
             << fixed << setprecision(2)
             << selected->rentPerDay << endl;
        cout << "Total Amount: Rs. " << total << endl;
        cout << "Vehicle rented successfully!\n";
    }

    void returnVehicle() {
        int id;

        cout << "\nEnter Vehicle ID to return: ";
        cin >> id;

        for (auto& vehicle : vehicles) {
            if (vehicle.id == id) {
                if (vehicle.isRented) {
                    vehicle.isRented = false;
                    cout << "Vehicle " << vehicle.brand
                         << " " << vehicle.model
                         << " returned successfully!\n";
                } else {
                    cout << "This vehicle is not currently rented.\n";
                }
                return;
            }
        }

        cout << "Invalid vehicle ID!\n";
    }

    void menu() {
        int choice;

        do {
            cout << "\n====================================\n";
            cout << "       VEHICLE RENTAL SYSTEM\n";
            cout << "====================================\n";
            cout << "1. Display All Vehicles\n";
            cout << "2. Rent a Vehicle\n";
            cout << "3. Return a Vehicle\n";
            cout << "4. Exit\n";
            cout << "====================================\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    displayVehicles();
                    break;

                case 2:
                    rentVehicle();
                    break;

                case 3:
                    returnVehicle();
                    break;

                case 4:
                    cout << "Thank you for using "
                         << "the Vehicle Rental System!\n";
                    break;

                default:
                    cout << "Invalid choice! Please try again.\n";
            }

        } while (choice != 4);
    }
};

int main() {
    RentalSystem system;
    system.menu();
    return 0;
}