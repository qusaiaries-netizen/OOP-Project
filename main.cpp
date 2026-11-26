
#include <iostream>
#include <string>
#include <limits>

#include "DispatchCenter.hpp"
#include "Emergency.hpp"
#include "RescueUnit.hpp"
#include "FireTruck.hpp"
#include "RescueBoat.hpp"

using namespace std;


// This function takes an integer input from the user
// It also checks if the user enters a valid whole number

int readInt(const string& message)
{
    int number;

    while (true)
    {
        cout << message;

        if (cin >> number)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }

        cout << "Please enter a valid number." << endl;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


// This function takes text input from the user
// We use getline because location or name can have spaces

string readText(const string& message)
{
    string value;

    cout << message;
    getline(cin, value);

    return value;
}



int main()
{
    // Creating our DispatchCenter object
    // This object will manage all emergencies and rescue units

    DispatchCenter center;

    int choice;


    // Main menu will keep running until user enters 0

    do
    {
        cout << "\n===== CITY DISASTER RESPONSE SYSTEM =====" << endl;

        cout << "1. Report Emergency" << endl;
        cout << "2. Register Rescue Unit" << endl;
        cout << "3. View Records" << endl;
        cout << "4. Dispatch Rescue Unit" << endl;
        cout << "5. Search Emergency" << endl;
        cout << "0. Exit" << endl;

        choice = readInt("Enter your choice: ");


        // OPTION 1: Reporting an emergency

        if (choice == 1)
        {
            cout << "\n1. Fire" << endl;
            cout << "2. Flood" << endl;

            int type = readInt("Enter emergency type: ");

            if (type != 1 && type != 2)
            {
                cout << "Invalid emergency type." << endl;
                continue;
            }

            int id = readInt("Enter Emergency ID: ");

            string location = readText("Enter Location: ");

            int severity = readInt("Enter Severity (1-5): ");

            bool added = false;


            // If the emergency is Fire
            if (type == 1)
            {
                int trapped = readInt("Number of people trapped: ");

                // Calling our DispatchCenter function
                added = center.reportFire(id, location,
                                          severity, trapped);
            }

            // If the emergency is Flood
            else
            {
                int water = readInt("Water level in cm: ");

                added = center.reportFlood(id, location,
                                           severity, water);
            }


            // Checking if emergency was successfully added
            if (added)
            {
                cout << "Emergency reported successfully." << endl;
            }
            else
            {
                cout << "Could not report emergency." << endl;
                cout << "Check ID, values or storage limit." << endl;
            }
        }



        // OPTION 2: Registering a rescue unit

        else if (choice == 2)
        {
            cout << "\n1. Fire Truck" << endl;
            cout << "2. Rescue Boat" << endl;

            int type = readInt("Enter rescue unit type: ");

            if (type != 1 && type != 2)
            {
                cout << "Invalid rescue unit type." << endl;
                continue;
            }

            int id = readInt("Enter Unit ID: ");

            string name = readText("Enter Unit Name: ");


            // Parent class pointer for rescue units
            RescueUnit* unit = nullptr;


            // Creating the object according to selected type
            if (type == 1)
            {
                unit = new FireTruck(id, name);
            }
            else
            {
                unit = new RescueBoat(id, name);
            }


            // Registering the unit in DispatchCenter
            if (center.registerUnit(unit))
            {
                cout << "Rescue unit registered successfully." << endl;
            }
            else
            {
                // If registration fails, center has not stored it
                // So we have to delete the object ourselves
                delete unit;

                cout << "Could not register rescue unit." << endl;
                cout << "Check ID, name or storage limit." << endl;
            }
        }



        // OPTION 3: Viewing all records

        else if (choice == 3)
        {
            cout << "\n----- EMERGENCIES -----" << endl;

            // Displays all fire and flood emergencies
            center.viewEmergencies();


            cout << "\n----- RESCUE UNITS -----" << endl;

            // Displays all registered fire trucks and boats
            center.viewUnits();
        }



        // OPTION 4: Manually dispatching a rescue unit

        else if (choice == 4)
        {
            int incidentId = readInt("Enter Emergency ID: ");

            int unitId = readInt("Enter Rescue Unit ID: ");


            // DispatchCenter will check:
            // Does the emergency exist?
            // Is the unit available?
            // Can the unit handle this emergency?

            bool dispatched = center.dispatch(incidentId, unitId);


            if (dispatched)
            {
                cout << "Rescue unit dispatched successfully." << endl;
            }
            else
            {
                cout << "Dispatch failed." << endl;
                cout << "Check IDs, availability or unit type." << endl;
            }
        }



        // OPTION 5: Searching for an emergency

        else if (choice == 5)
        {
            cout << "\n1. Search by ID" << endl;
            cout << "2. Search by Location" << endl;

            int searchType = readInt("Enter search type: ");


            // Pointer to store the emergency we find
            Emergency* result = nullptr;


            if (searchType == 1)
            {
                int id = readInt("Enter Emergency ID: ");

                result = center.findIncident(id);
            }

            else if (searchType == 2)
            {
                string location = readText("Enter Location: ");

                result = center.findIncident(location);
            }

            else
            {
                cout << "Invalid search choice." << endl;
                continue;
            }


            // If result is nullptr, no emergency was found
            if (result == nullptr)
            {
                cout << "Emergency not found." << endl;
            }
            else
            {
                // Calls Fire or Flood display automatically
                result->display();
            }
        }


        // If user enters a number other than 0 to 5

        else if (choice != 0)
        {
            cout << "Invalid menu choice." << endl;
        }

    } while (choice != 0);


    cout << "Program closed." << endl;

    return 0;
}
