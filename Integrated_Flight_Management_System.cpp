#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int maxflights = 220;
const int maxcleared = 1000;

struct Flight
{
    int flightID;
    string source;
    string destination;
    string airline;
    string departureTime;
    string arrivalTime;
    double duration;
    double ticketPrice;
    string status;
    int delayMinutes;
    int priorityScore;
};

struct Node
{
    Flight data;
    Node* left;
    Node* right;
    Node* p;
};

Node* root = NULL;
Flight heap[maxflights + 1];
int heapsize = 0;
int clearedids[maxcleared];
int clearedcount = 0;

int TimeToMinutes(string time);
int DurationToMinutes(double duration);
string MinutesToTime(int minutes);
int CalculatePriority(Flight flight);
bool HigherPriority(Flight a, Flight b);
int SearchHeap(int id);
bool WasCleared(int id);
void RestoreHeap(int i);
void MaxHeapify(Flight arr[], int count, int i);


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
            cout << "duplicate flight id!" << endl;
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

void DeleteBSTNode(int id)
{
    Node* z = SearchFlight(root, id);

    if (z == NULL)
    {
        cout << "flight not found!" << endl;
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
}

int TimeToMinutes(string time)
{
    if (time.length() != 5 || time[2] != ':')
        return 0;

    int hour = (time[0] - '0') * 10 + (time[1] - '0');
    int minute = (time[3] - '0') * 10 + (time[4] - '0');
    return hour * 60 + minute;
}

int DurationToMinutes(double duration)
{
    return (int)(duration * 60);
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

bool ValidTime(string time)
{
    if (time.length() != 5 || time[2] != ':')
        return false;

    if (time[0] < '0' || time[0] > '9' ||
        time[1] < '0' || time[1] > '9' ||
        time[3] < '0' || time[3] > '9' ||
        time[4] < '0' || time[4] > '9')
        return false;

    int hour = (time[0] - '0') * 10 + (time[1] - '0');
    int minute = (time[3] - '0') * 10 + (time[4] - '0');
    return hour <= 23 && minute <= 59;
}

bool ValidDelay(int delay)
{
    return delay >= 0 && delay <= 99;
}

void DisplayFlight(Node* x)
{
    cout << endl;
    cout << "flight id: " << x->data.flightID << endl;
    cout << "source: " << x->data.source << endl;
    cout << "destination: " << x->data.destination << endl;
    cout << "airline: " << x->data.airline << endl;
    cout << "departure: " << x->data.departureTime << endl;
    cout << "arrival: " << x->data.arrivalTime << endl;
    cout << "duration: " << x->data.duration << " hours" << endl;
    cout << "ticket price: " << x->data.ticketPrice << endl;
    cout << "status: " << x->data.status << endl;
    cout << "delay: " << x->data.delayMinutes << " minutes" << endl;
    cout << "priority score: " << x->data.priorityScore << endl;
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

    cout << "enter destination: ";
    cin >> destination;
    SearchDestination(root, destination, found);

    if (!found)
        cout << "no flights found for this destination!" << endl;
}

// ---------------- MAX-HEAP FUNCTIONS: PHASE 2 ----------------

int CalculatePriority(Flight flight)
{
    int basepriority = 100;

    if (flight.status == "Delayed")
        basepriority = 200;
    else if (flight.status == "Emergency")
        basepriority = 300;

    return basepriority + flight.delayMinutes;
}

bool HigherPriority(Flight a, Flight b)
{
    if (a.priorityScore != b.priorityScore)
        return a.priorityScore > b.priorityScore;

    if (a.departureTime != b.departureTime)
        return a.departureTime < b.departureTime;

    return a.flightID < b.flightID;
}

void MaxHeapify(Flight arr[], int count, int i)
{
    int left = 2 * i;
    int right = 2 * i + 1;
    int largest = i;

    if (left <= count && HigherPriority(arr[left], arr[largest]))
        largest = left;

    if (right <= count && HigherPriority(arr[right], arr[largest]))
        largest = right;

    if (largest != i)
    {
        Flight temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        MaxHeapify(arr, count, largest);
    }
}

void BuildMaxHeap()
{
    for (int i = heapsize / 2; i >= 1; i--)
        MaxHeapify(heap, heapsize, i);
}

void HeapIncreaseKey(int i)
{
    while (i > 1)
    {
        int parent = i / 2;

        if (HigherPriority(heap[i], heap[parent]))
        {
            Flight temp = heap[i];
            heap[i] = heap[parent];
            heap[parent] = temp;
            i = parent;
        }
        else
            break;
    }
}

void MaxHeapInsert(Flight flight)
{
    if (heapsize >= maxflights)
    {
        cout << "departure queue is full." << endl;
        return;
    }

    flight.priorityScore = CalculatePriority(flight);
    heapsize++;
    heap[heapsize] = flight;
    HeapIncreaseKey(heapsize);
}

int SearchHeap(int id)
{
    for (int i = 1; i <= heapsize; i++)
    {
        if (heap[i].flightID == id)
            return i;
    }
    return -1;
}

bool WasCleared(int id)
{
    for (int i = 0; i < clearedcount; i++)
    {
        if (clearedids[i] == id)
            return true;
    }
    return false;
}

void AddClearedID(int id)
{
    if (!WasCleared(id) && clearedcount < maxcleared)
    {
        clearedids[clearedcount] = id;
        clearedcount++;
    }
}

void RestoreHeap(int i)
{
    if (i < 1 || i > heapsize)
        return;

    if (i > 1 && HigherPriority(heap[i], heap[i / 2]))
        HeapIncreaseKey(i);
    else
        MaxHeapify(heap, heapsize, i);
}

void RemoveFromHeap(int index, bool markcleared)
{
    if (index < 1 || index > heapsize)
        return;

    int id = heap[index].flightID;
    heap[index] = heap[heapsize];
    heapsize--;

    if (index <= heapsize)
        RestoreHeap(index);

    if (markcleared)
        AddClearedID(id);
}

void DisplayHeapFlight(Flight flight)
{
    cout << "flight id: " << flight.flightID << endl;
    cout << "source: " << flight.source << endl;
    cout << "destination: " << flight.destination << endl;
    cout << "airline: " << flight.airline << endl;
    cout << "departure: " << flight.departureTime << endl;
    cout << "arrival: " << flight.arrivalTime << endl;
    cout << "duration: " << flight.duration << " hours" << endl;
    cout << "status: " << flight.status << endl;
    cout << "delay: " << flight.delayMinutes << " minutes" << endl;
    cout << "priority score: " << flight.priorityScore << endl;
}


void AddFlight()
{
    Flight f;

    if (heapsize >= maxflights)
    {
        cout << "departure queue is full." << endl;
        return;
    }

    cout << endl << "enter flight id: ";
    cin >> f.flightID;

    if (SearchFlight(root, f.flightID) != NULL || WasCleared(f.flightID))
    {
        cout << "flight id already exists or was cleared." << endl;
        return;
    }

    cout << "enter source: ";
    cin >> f.source;
    cout << "enter destination: ";
    cin >> f.destination;
    cout << "enter airline: ";
    cin >> f.airline;
    cout << "enter departure time (hh:mm): ";
    cin >> f.departureTime;
    cout << "enter arrival time (hh:mm): ";
    cin >> f.arrivalTime;
    cout << "enter duration in hours (e.g. 1.75): ";
    cin >> f.duration;
    cout << "enter ticket price: ";
    cin >> f.ticketPrice;
    cout << "enter status (Scheduled/Delayed): ";
    cin >> f.status;

    if (!ValidTime(f.departureTime) || !ValidTime(f.arrivalTime))
    {
        cout << "invalid time! use 24-hour HH:MM format." << endl;
        return;
    }

    if (f.duration <= 0 || f.ticketPrice < 0)
    {
        cout << "invalid duration or ticket price." << endl;
        return;
    }

    if (f.status != "Scheduled" && f.status != "Delayed")
    {
        cout << "invalid status." << endl;
        return;
    }

    f.delayMinutes = 0;

    if (f.status == "Delayed")
    {
        cout << "enter delay minutes (0-99): ";
        cin >> f.delayMinutes;

        if (!ValidDelay(f.delayMinutes))
        {
            cout << "delay must be between 0 and 99." << endl;
            return;
        }
    }

    f.priorityScore = CalculatePriority(f);
    InsertFlight(f);
    MaxHeapInsert(f);
    cout << "flight added to the database and departure queue." << endl;
}

void FindFlight()
{
    int id;
    cout << "enter flight id: ";
    cin >> id;

    Node* x = SearchFlight(root, id);

    if (x == NULL)
        cout << "flight not found!" << endl;
    else
        DisplayFlight(x);
}

void DeleteFlight(int id)
{
    Node* x = SearchFlight(root, id);

    if (x == NULL)
    {
        cout << "flight not found!" << endl;
        return;
    }

    int index = SearchHeap(id);

    if (index != -1)
        RemoveFromHeap(index, false);

    DeleteBSTNode(id);
    cout << "flight deleted from the database." << endl;
}

void ModifyFlightStatus()
{
    int id, choice, minutes;
    cout << "enter flight id: ";
    cin >> id;

    Node* x = SearchFlight(root, id);

    if (x == NULL)
    {
        cout << "flight not found!" << endl;
        return;
    }

    if (WasCleared(id))
    {
        cout << "this flight has already been cleared and cannot be updated in the queue." << endl;
        return;
    }

    if (x->data.status == "Emergency")
    {
        cout << "an emergency flight cannot be changed back to another status." << endl;
        return;
    }

    cout << "1. Delayed" << endl;
    cout << "2. Scheduled" << endl;
    cout << "3. Cancel flight" << endl;
    cout << "enter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        cout << "enter delay minutes (0-99): ";
        cin >> minutes;

        if (!ValidDelay(minutes))
        {
            cout << "invalid delay." << endl;
            return;
        }

        x->data.status = "Delayed";
        x->data.delayMinutes = minutes;
    }
    else if (choice == 2)
    {
        x->data.status = "Scheduled";
        x->data.delayMinutes = 0;
    }
    else if (choice == 3)
    {
        DeleteFlight(id);
        return;
    }
    else
    {
        cout << "invalid choice." << endl;
        return;
    }

    x->data.priorityScore = CalculatePriority(x->data);
    int index = SearchHeap(id);

    if (index != -1)
    {
        heap[index] = x->data;
        RestoreHeap(index);
    }

    cout << "flight status updated successfully." << endl;
}

void RegisterFlight()
{
    AddFlight();
}

void ViewNextFlight()
{
    if (heapsize == 0)
    {
        cout << "departure queue is empty." << endl;
        return;
    }

    cout << endl << "next flight to depart:" << endl;
    DisplayHeapFlight(heap[1]);
}

void ClearFlight()
{
    int id;
    cout << "enter flight id to clear: ";
    cin >> id;

    int index = SearchHeap(id);

    if (index == -1)
    {
        cout << "flight not found in departure queue." << endl;
        return;
    }

    RemoveFromHeap(index, true);
    cout << "flight cleared from departure queue. its bst record is still saved." << endl;
}

void DeclareEmergency()
{
    int id, delay;
    cout << "enter flight id: ";
    cin >> id;

    int index = SearchHeap(id);

    if (index == -1)
    {
        cout << "flight not found in departure queue." << endl;
        return;
    }

    if (heap[index].status == "Emergency")
    {
        cout << "flight is already an emergency." << endl;
        return;
    }

    cout << "enter delay minutes (0-99): ";
    cin >> delay;

    if (!ValidDelay(delay))
    {
        cout << "invalid delay." << endl;
        return;
    }

    heap[index].status = "Emergency";
    heap[index].delayMinutes = delay;
    heap[index].priorityScore = CalculatePriority(heap[index]);

    Node* x = SearchFlight(root, id);
    if (x != NULL)
        x->data = heap[index];

    RestoreHeap(index);
    cout << "flight declared as emergency." << endl;
}

void UpdateDelay()
{
    int id, delay;
    cout << "enter flight id: ";
    cin >> id;

    if (WasCleared(id))
    {
        cout << "this flight has already been cleared and cannot be updated in the queue." << endl;
        return;
    }

    int index = SearchHeap(id);

    if (index == -1)
    {
        cout << "flight not found in departure queue." << endl;
        return;
    }

    cout << "enter new delay minutes (0-99): ";
    cin >> delay;

    if (!ValidDelay(delay))
    {
        cout << "invalid delay." << endl;
        return;
    }

    heap[index].delayMinutes = delay;

    if (heap[index].status == "Scheduled" && delay > 0)
        heap[index].status = "Delayed";
    else if (heap[index].status == "Delayed" && delay == 0)
        heap[index].status = "Scheduled";

    heap[index].priorityScore = CalculatePriority(heap[index]);

    Node* x = SearchFlight(root, id);
    if (x != NULL)
        x->data = heap[index];

    RestoreHeap(index);
    cout << "delay updated successfully." << endl;
    cout << "new priority: " << heap[SearchHeap(id)].priorityScore << endl;
}

void PrintFlight(Flight flight, int number)
{
    cout << number << ". id: " << flight.flightID
         << " | " << flight.source << " to " << flight.destination
         << " | " << flight.airline
         << " | departure: " << flight.departureTime
         << " | status: " << flight.status
         << " | delay: " << flight.delayMinutes
         << " | priority: " << flight.priorityScore << endl;
}

void DisplayBoard()
{
    if (heapsize == 0)
    {
        cout << "departure queue is empty." << endl;
        return;
    }

    Flight tempheap[maxflights + 1];
    int tempsize = heapsize;

    for (int i = 1; i <= heapsize; i++)
        tempheap[i] = heap[i];

    cout << endl << "departure board - highest priority first" << endl;
    int number = 1;

    while (tempsize > 0)
    {
        PrintFlight(tempheap[1], number);
        tempheap[1] = tempheap[tempsize];
        tempsize--;

        if (tempsize > 0)
            MaxHeapify(tempheap, tempsize, 1);

        number++;
    }

    cout << "original heap has not changed." << endl;
}

void DisplayHeap()
{
    if (heapsize == 0)
    {
        cout << "departure queue is empty." << endl;
        return;
    }

    cout << endl << "current heap array:" << endl;

    for (int i = 1; i <= heapsize; i++)
        cout << "index " << i << ": flight " << heap[i].flightID
             << ", priority " << heap[i].priorityScore << endl;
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
             << x->data.arrivalTime << ","
             << x->data.duration << ","
             << x->data.ticketPrice << ","
             << x->data.status << ","
             << x->data.delayMinutes << endl;

        SaveFlights(x->right, file);
    }
}

void SaveToFile()
{
    ofstream file("flights.txt");

    if (!file)
    {
        cout << "cannot open flights.txt." << endl;
        return;
    }

    SaveFlights(root, file);
    file.close();
    cout << "bst records saved to flights.txt." << endl;
}

void SavePriorityFile()
{
    ofstream file("priority_flights.txt");

    if (!file)
    {
        cout << "cannot open priority_flights.txt." << endl;
        return;
    }

    for (int i = 1; i <= heapsize; i++)
    {
        file << heap[i].flightID << ","
             << heap[i].source << ","
             << heap[i].destination << ","
             << heap[i].airline << ","
             << heap[i].departureTime << ","
             << heap[i].arrivalTime << ","
             << heap[i].duration << ","
             << heap[i].ticketPrice << ","
             << heap[i].status << ","
             << heap[i].delayMinutes << endl;
    }

    file.close();
    cout << "departure queue saved to priority_flights.txt." << endl;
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

bool ReadFlightLine(ifstream& file, Flight& f)
{
    string id, duration, price, delay;

    if (!getline(file, id, ','))
        return false;
    if (!getline(file, f.source, ',')) return false;
    if (!getline(file, f.destination, ',')) return false;
    if (!getline(file, f.airline, ',')) return false;
    if (!getline(file, f.departureTime, ',')) return false;
    if (!getline(file, f.arrivalTime, ',')) return false;
    if (!getline(file, duration, ',')) return false;
    if (!getline(file, price, ',')) return false;
    if (!getline(file, f.status, ',')) return false;
    if (!getline(file, delay)) return false;

    f.flightID = stoi(id);
    f.duration = stod(duration);
    f.ticketPrice = stod(price);
    f.delayMinutes = stoi(delay);

    if (f.status == "Scheduled")
        f.delayMinutes = 0;

    f.priorityScore = CalculatePriority(f);
    return true;
}

void LoadFromFile()
{
    ifstream file("flights.txt");

    if (!file)
    {
        cout << "no saved bst file found." << endl;
        return;
    }

    ClearTree(root);
    root = NULL;

    Flight f;
    while (ReadFlightLine(file, f))
        InsertFlight(f);

    file.close();
    cout << "bst records loaded successfully." << endl;
}

void LoadPriorityFile()
{
    ifstream file("priority_flights.txt");

    if (!file)
    {
        cout << "no saved departure queue found." << endl;
        return;
    }

    heapsize = 0;
    clearedcount = 0;

    Flight f;
    while (heapsize < maxflights && ReadFlightLine(file, f))
    {
        if ((f.status == "Scheduled" || f.status == "Delayed" || f.status == "Emergency") &&
            ValidTime(f.departureTime) && ValidTime(f.arrivalTime) &&
            ValidDelay(f.delayMinutes) && f.duration > 0)
        {
            if (f.status == "Scheduled")
                f.delayMinutes = 0;

            f.priorityScore = CalculatePriority(f);

            Node* x = SearchFlight(root, f.flightID);
            if (x == NULL)
                InsertFlight(f);
            else
                x->data = f;

            MaxHeapInsert(f);
        }
    }

    file.close();
    BuildMaxHeap();
    cout << "departure queue loaded and max-heap rebuilt." << endl;
}

void LoadTestData()
{
    if (heapsize + 6 > maxflights)
    {
        cout << "not enough space in departure queue." << endl;
        return;
    }

    Flight flights[6] =
    {
        {201, "Lahore", "Karachi", "PIA", "09:30", "11:15", 1.75, 18000, "Scheduled", 0, 100},
        {202, "Karachi", "Islamabad", "Airblue", "08:00", "10:00", 2.00, 22000, "Scheduled", 0, 100},
        {203, "Islamabad", "Lahore", "SereneAir", "10:15", "11:15", 1.00, 12000, "Delayed", 20, 220},
        {204, "Lahore", "Skardu", "PIA", "11:00", "12:15", 1.25, 24000, "Scheduled", 0, 100},
        {205, "Multan", "Karachi", "PIA", "07:45", "09:30", 1.75, 16000, "Delayed", 35, 235},
        {206, "Karachi", "Lahore", "AirSial", "09:00", "10:45", 1.75, 19000, "Delayed", 10, 210}
    };

    for (int i = 0; i < 6; i++)
    {
        if (SearchFlight(root, flights[i].flightID) == NULL &&
            SearchHeap(flights[i].flightID) == -1 && !WasCleared(flights[i].flightID))
        {
            flights[i].priorityScore = CalculatePriority(flights[i]);
            InsertFlight(flights[i]);
            MaxHeapInsert(flights[i]);
        }
        else
            cout << "test flight " << flights[i].flightID << " already exists; skipped." << endl;
    }

    BuildMaxHeap();
    cout << "test flights loaded into bst and departure queue." << endl;
}

void ShowMenu()
{
    cout << endl << "========== FLIGHT MANAGEMENT SYSTEM ==========" << endl;
    cout << "PHASE 1 - FLIGHT DATABASE (BST)" << endl;
    cout << "1. Add/register new flight" << endl;
    cout << "2. Search flight by ID" << endl;
    cout << "3. Delete flight from database" << endl;
    cout << "4. Display all flights" << endl;
    cout << "5. Search flights by destination" << endl;
    cout << "6. Modify flight status" << endl;
    cout << "7. Save BST records" << endl;
    cout << "8. Load BST records" << endl;
    cout << endl << "PHASE 2 - DEPARTURE PRIORITY QUEUE (MAX-HEAP)" << endl;
    cout << "9. View next flight" << endl;
    cout << "10. Clear flight from departure queue" << endl;
    cout << "11. Declare emergency" << endl;
    cout << "12. Update delay minutes" << endl;
    cout << "13. Display departure board" << endl;
    cout << "14. Display heap array" << endl;
    cout << "15. Save departure queue" << endl;
    cout << "16. Load departure queue" << endl;
    cout << "17. Load supplied test data" << endl;
    cout << "0. Save and exit" << endl;
    cout << "enter choice: ";
}

int main()
{
    int choice;

    LoadFromFile();
    LoadPriorityFile();

    do
    {
        ShowMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            RegisterFlight();
            break;
        case 2:
            FindFlight();
            break;
        case 3:
        {
            int id;
            cout << "enter flight id: ";
            cin >> id;
            DeleteFlight(id);
            break;
        }
        case 4:
            if (root == NULL)
                cout << "no flights available." << endl;
            else
                Inorder(root);
            break;
        case 5:
            SurpriseFeature();
            break;
        case 6:
            ModifyFlightStatus();
            break;
        case 7:
            SaveToFile();
            break;
        case 8:
            LoadFromFile();
            LoadPriorityFile();
            break;
        case 9:
            ViewNextFlight();
            break;
        case 10:
            ClearFlight();
            break;
        case 11:
            DeclareEmergency();
            break;
        case 12:
            UpdateDelay();
            break;
        case 13:
            DisplayBoard();
            break;
        case 14:
            DisplayHeap();
            break;
        case 15:
            SavePriorityFile();
            break;
        case 16:
            LoadPriorityFile();
            break;
        case 17:
            LoadTestData();
            break;
        case 0:
            SaveToFile();
            SavePriorityFile();
            cout << "program ended." << endl;
            break;
        default:
            cout << "invalid choice." << endl;
        }

    } while (choice != 0);

    return 0;
}
