
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct Flight
{
    int flightID;
    string source;
    string destination;
    string airline;
    string departureTime;
    string duration;
    double ticketPrice;
    string status;
    int adjustmentMinutes;
};

struct Node
{
    Flight data;
    Node* left;
    Node* right;
    Node* p;
};

Node* root = NULL;

int TimeToMinutes(string time);
int DurationToMinutes(string duration);
string MinutesToTime(int minutes);

void InsertFlight(Flight f)
{
    Node* newNode = new Node;

    newNode->data = f;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->p = NULL;

    Node* x = root;
    Node* y = NULL;

    while (x != NULL)
    {
        y = x;

        if (f.flightID == x->data.flightID)
        {
            cout << "Duplicate Flight ID!" << endl;
            delete newNode;
            return;
        }
        else if (f.flightID < x->data.flightID)
            x = x->left;
        else
            x = x->right;
    }

    newNode->p = y;

    if (y == NULL)
        root = newNode;
    else if (f.flightID < y->data.flightID)
        y->left = newNode;
    else
        y->right = newNode;
}

Node* SearchFlight(Node* x, int id)
{
    if (x == NULL || id == x->data.flightID)
        return x;

    if (id < x->data.flightID)
        return SearchFlight(x->left, id);
    else
        return SearchFlight(x->right, id);
}

Node* TreeMinimum(Node* x)
{
    while (x->left != NULL)
        x = x->left;

    return x;
}

void Transplant(Node* u, Node* v)
{
    if (u->p == NULL)
        root = v;
    else if (u == u->p->left)
        u->p->left = v;
    else
        u->p->right = v;

    if (v != NULL)
        v->p = u->p;
}

void DeleteFlight(int id)
{
    Node* z = SearchFlight(root, id);

    if (z == NULL)
    {
        cout << "Flight not found!" << endl;
        return;
    }

    if (z->left == NULL)
        Transplant(z, z->right);

    else if (z->right == NULL)
        Transplant(z, z->left);

    else
    {
        Node* y = TreeMinimum(z->right);

        if (y->p != z)
        {
            Transplant(y, y->right);

            y->right = z->right;
            y->right->p = y;
        }

        Transplant(z, y);

        y->left = z->left;
        y->left->p = y;
    }

    delete z;

    cout << "Flight deleted successfully!" << endl;
}

int TimeToMinutes(string time)
{
    if (time.length() != 5 || time[2] != ':')
        return 0;

    int hour = (time[0] - '0') * 10 + (time[1] - '0');
    int minute = (time[3] - '0') * 10 + (time[4] - '0');

    return hour * 60 + minute;
}

int DurationToMinutes(string duration)
{
    if (duration.length() == 5 && duration[2] == ':')
        return TimeToMinutes(duration);

    double hours = stod(duration);

    return (int)(hours * 60 + 0.5);
}

string MinutesToTime(int minutes)
{
    minutes = minutes % 1440;

    if (minutes < 0)
        minutes = minutes + 1440;

    int hour = minutes / 60;
    int minute = minutes % 60;

    string time = "";

    if (hour < 10)
        time = "0";

    time = time + to_string(hour) + ":";

    if (minute < 10)
        time = time + "0";

    time = time + to_string(minute);

    return time;
}

void DisplayFlight(Node* x)
{
    int departure = TimeToMinutes(x->data.departureTime);
    int duration = DurationToMinutes(x->data.duration);

    int eta = departure + duration;

    if (x->data.status == "Delayed")
        eta = eta + x->data.adjustmentMinutes;

    else if (x->data.status == "Early")
        eta = eta - x->data.adjustmentMinutes;

    cout << endl;
    cout << "Flight ID: " << x->data.flightID << endl;
    cout << "Source: " << x->data.source << endl;
    cout << "Destination: " << x->data.destination << endl;
    cout << "Airline: " << x->data.airline << endl;
    cout << "Departure: " << x->data.departureTime << endl;
    cout << "Duration: " << x->data.duration << endl;
    cout << "Ticket Price: " << x->data.ticketPrice << endl;
    cout << "Status: " << x->data.status << endl;

    if (x->data.status == "Delayed")
        cout << "Delayed By: " << x->data.adjustmentMinutes << " minutes" << endl;

    else if (x->data.status == "Early")
        cout << "Early By: " << x->data.adjustmentMinutes << " minutes" << endl;

    cout << "Expected Arrival: " << MinutesToTime(eta) << endl;
}

void Inorder(Node* x)
{
    if (x != NULL)
    {
        Inorder(x->left);
        DisplayFlight(x);
        Inorder(x->right);
    }
}

void AddFlight()
{
    Flight f;

    cout << endl << "Enter Flight ID: ";
    cin >> f.flightID;

    if (SearchFlight(root, f.flightID) != NULL)
    {
        cout << "Duplicate Flight ID!" << endl;
        return;
    }

    cout << "Enter Source: ";
    cin >> f.source;

    cout << "Enter Destination: ";
    cin >> f.destination;

    cout << "Enter Airline: ";
    cin >> f.airline;

    cout << "Enter Departure Time (HH:MM): ";
    cin >> f.departureTime;

    cout << "Enter Duration (HH:MM): ";
    cin >> f.duration;

    cout << "Enter Ticket Price: ";
    cin >> f.ticketPrice;

    f.status = "Scheduled";
    f.adjustmentMinutes = 0;

    InsertFlight(f);

    cout << "Flight added successfully!" << endl;
}

void FindFlight()
{
    int id;

    cout << endl << "Enter Flight ID: ";
    cin >> id;

    Node* x = SearchFlight(root, id);

    if (x == NULL)
        cout << "Flight not found!" << endl;
    else
        DisplayFlight(x);
}

void ModifyFlightStatus()
{
    int id;
    int choice;
    int minutes;

    cout << endl << "Enter Flight ID: ";
    cin >> id;

    Node* x = SearchFlight(root, id);

    if (x == NULL)
    {
        cout << "Flight not found!" << endl;
        return;
    }

    cout << endl << "1. Delayed" << endl;
    cout << "2. Early" << endl;
    cout << "3. Scheduled" << endl;
    cout << "4. Cancelled (Delete Flight)" << endl;

    cout << "Enter new status: ";
    cin >> choice;

    if (choice == 1)
    {
        cout << "Enter delay in minutes: ";
        cin >> minutes;

        if (minutes <= 0)
        {
            cout << "Invalid time!" << endl;
            return;
        }

        x->data.status = "Delayed";
        x->data.adjustmentMinutes = minutes;
    }

    else if (choice == 2)
    {
        cout << "Enter how many minutes early: ";
        cin >> minutes;

        if (minutes <= 0)
        {
            cout << "Invalid time!" << endl;
            return;
        }

        x->data.status = "Early";
        x->data.adjustmentMinutes = minutes;
    }

    else if (choice == 3)
    {
        x->data.status = "Scheduled";
        x->data.adjustmentMinutes = 0;
    }

    else if (choice == 4)
    {
        DeleteFlight(id);
        return;
    }

    else
    {
        cout << "Invalid choice!" << endl;
        return;
    }

    cout << "Flight status updated successfully!" << endl;

    DisplayFlight(x);
}

void SearchDestination(Node* x, string destination, bool& found)
{
    if (x != NULL)
    {
        SearchDestination(x->left, destination, found);

        if (x->data.destination == destination)
        {
            DisplayFlight(x);
            found = true;
        }

        SearchDestination(x->right, destination, found);
    }
}

void SurpriseFeature()
{
    string destination;
    bool found = false;

    cout << endl << "Enter Destination: ";
    cin >> destination;

    SearchDestination(root, destination, found);

    if (!found)
        cout << "No flights found for this destination!" << endl;
}

void SaveFlights(Node* x, ofstream& file)
{
    if (x != NULL)
    {
        SaveFlights(x->left, file);

        file << x->data.flightID << ","
            << x->data.source << ","
            << x->data.destination << ","
            << x->data.airline << ","
            << x->data.departureTime << ","
            << x->data.duration << ","
            << x->data.ticketPrice << ","
            << x->data.status << ","
            << x->data.adjustmentMinutes << endl;

        SaveFlights(x->right, file);
    }
}

void SaveToFile()
{
    ofstream file("flights.txt");

    if (!file)
    {
        cout << "File cannot be opened!" << endl;
        return;
    }

    SaveFlights(root, file);

    file.close();

    cout << "Records saved successfully!" << endl;
}

void ClearTree(Node* x)
{
    if (x != NULL)
    {
        ClearTree(x->left);
        ClearTree(x->right);
        delete x;
    }
}

void LoadFromFile()
{
    ifstream file("flights.txt");

    if (!file)
    {
        cout << "No saved file found!" << endl;
        return;
    }

    ClearTree(root);
    root = NULL;

    Flight f;
    string id;
    string price;
    string adjustment;

    while (getline(file, id, ','))
    {
        if (!getline(file, f.source, ','))
            break;

        if (!getline(file, f.destination, ','))
            break;

        if (!getline(file, f.airline, ','))
            break;

        if (!getline(file, f.departureTime, ','))
            break;

        if (!getline(file, f.duration, ','))
            break;

        if (!getline(file, price, ','))
            break;

        if (!getline(file, f.status, ','))
            break;

        if (!getline(file, adjustment))
            break;

        f.flightID = stoi(id);
        f.ticketPrice = stod(price);
        f.adjustmentMinutes = stoi(adjustment);

        InsertFlight(f);
    }

    file.close();

    cout << "Records loaded successfully!" << endl;
}

int main()
{
    int choice;

    LoadFromFile();

    do
    {
        cout << endl << "========== FLIGHT MANAGEMENT SYSTEM ==========" << endl;
        cout << "1. Add New Flight" << endl;
        cout << "2. Search Flight by ID" << endl;
        cout << "3. Delete Flight by ID" << endl;
        cout << "4. Display All Flights" << endl;
        cout << "5. Calculate Duration and ETA" << endl;
        cout << "6. Surprise Feature" << endl;
        cout << "7. Save Flights to File" << endl;
        cout << "8. Load Flights from File" << endl;
        cout << "9. Modify Flight Status" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            AddFlight();
            break;

        case 2:
            FindFlight();
            break;

        case 3:
        {
            int id;

            cout << "Enter Flight ID: ";
            cin >> id;

            DeleteFlight(id);
            break;
        }

        case 4:
        case 5:
            if (root == NULL)
                cout << "No flights available!" << endl;
            else
                Inorder(root);
            break;

        case 6:
            SurpriseFeature();
            break;

        case 7:
            SaveToFile();
            break;

        case 8:
            LoadFromFile();
            break;

        case 9:
            ModifyFlightStatus();
            break;

        case 0:
            SaveToFile();
            cout << "Program ended." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}
