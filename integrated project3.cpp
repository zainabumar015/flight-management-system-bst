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

const int maxairports = 100;

struct Edge
{
    int flightID;
    int destination;
    Edge* next;
};

class Graph
{
public:
    string airports[maxairports];
    Edge* head[maxairports];
    int count;

    Graph()
    {
        count = 0;
        for (int i = 0; i < maxairports; i++)
            head[i] = NULL;
    }

    void Clear()
    {
        for (int i = 0; i < count; i++)
        {
            Edge* x = head[i];
            while (x != NULL)
            {
                Edge* temp = x;
                x = x->next;
                delete temp;
            }
            head[i] = NULL;
        }
        count = 0;
    }

    int FindAirport(string name)
    {
        for (int i = 0; i < count; i++)
        {
            if (airports[i] == name)
                return i;
        }
        return -1;
    }

    int AddAirport(string name)
    {
        int index = FindAirport(name);
        if (index != -1)
            return index;

        if (count >= maxairports)
            return -1;

        airports[count] = name;
        head[count] = NULL;
        count++;
        return count - 1;
    }

    void AddEdge(int id, int source, int destination)
    {
        Edge* newEdge = new Edge;
        newEdge->flightID = id;
        newEdge->destination = destination;
        newEdge->next = NULL;

        if (head[source] == NULL || id < head[source]->flightID)
        {
            newEdge->next = head[source];
            head[source] = newEdge;
            return;
        }

        Edge* x = head[source];
        while (x->next != NULL && x->next->flightID < id)
            x = x->next;

        newEdge->next = x->next;
        x->next = newEdge;
    }
};

Graph network;
void BuildGraph();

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
void BuildGraph();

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

// PHASE 2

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
    BuildMaxHeap();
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

    BuildMaxHeap();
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
    BuildGraph();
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
    BuildGraph();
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
    BuildGraph();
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
        << "  " << flight.source << " to " << flight.destination
        << "  " << flight.airline
        << "  departure: " << flight.departureTime
        << "  status: " << flight.status
        << "  delay: " << flight.delayMinutes
        << "  priority: " << flight.priorityScore << endl;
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

        SaveFlights(x->left, file);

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
    cout << "bst records saved in preorder to flights.txt." << endl;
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
            {
                cout << "heap flight " << f.flightID << " skipped: not found in BST." << endl;
                continue;
            }

            f.source = x->data.source;
            f.destination = x->data.destination;
            f.airline = x->data.airline;
            f.departureTime = x->data.departureTime;
            f.arrivalTime = x->data.arrivalTime;
            f.duration = x->data.duration;
            f.ticketPrice = x->data.ticketPrice;

            MaxHeapInsert(f);
        }
    }

    file.close();
    BuildMaxHeap();
    cout << "departure queue loaded and max-heap rebuilt." << endl;
    BuildGraph();
}

void LoadTestData()
{
    network.Clear();
    ClearTree(root);
    root = NULL;
    heapsize = 0;
    clearedcount = 0;

    Flight flights[18] =
    {
        {201, "Lahore", "Karachi", "PIA", "09:30", "11:15", 1.75, 18000, "Scheduled", 0, 100},
        {202, "Karachi", "Islamabad", "Airblue", "08:00", "10:00", 2.00, 22000, "Scheduled", 0, 100},
        {203, "Islamabad", "Lahore", "SereneAir", "10:15", "11:15", 1.00, 12000, "Delayed", 20, 220},
        {204, "Lahore", "Skardu", "PIA", "11:00", "12:15", 1.25, 24000, "Scheduled", 0, 100},
        {205, "Multan", "Karachi", "PIA", "07:45", "09:30", 1.75, 16000, "Delayed", 35, 235},
        {206, "Karachi", "Lahore", "AirSial", "09:00", "10:45", 1.75, 19000, "Delayed", 10, 210},
        {207, "Lahore", "Multan", "Airblue", "10:00", "11:15", 1.25, 9000, "Scheduled", 0, 100},
        {208, "Multan", "Islamabad", "SereneAir", "12:00", "13:30", 1.50, 8000, "Scheduled", 0, 100},
        {209, "Lahore", "Islamabad", "PIA", "14:00", "15:30", 1.50, 35000, "Scheduled", 0, 100},
        {210, "Karachi", "Multan", "AirSial", "12:00", "13:30", 1.50, 7000, "Scheduled", 0, 100},
        {211, "Lahore", "Faisalabad", "PIA", "10:30", "11:45", 1.25, 12000, "Scheduled", 0, 100},
        {212, "Faisalabad", "Islamabad", "Airblue", "13:00", "14:15", 1.25, 10000, "Scheduled", 0, 100},
        {213, "Lahore", "Quetta", "SereneAir", "09:00", "10:30", 1.50, 14000, "Scheduled", 0, 100},
        {214, "Quetta", "Islamabad", "PIA", "12:00", "13:30", 1.50, 10000, "Scheduled", 0, 100},
        {215, "Lahore", "Peshawar", "AirSial", "08:30", "10:00", 1.50, 13000, "Scheduled", 0, 100},
        {216, "Peshawar", "Islamabad", "Airblue", "11:00", "11:45", 0.75, 11000, "Scheduled", 0, 100},
        {217, "Lahore", "Sialkot", "PIA", "07:00", "08:00", 1.00, 7000, "Scheduled", 0, 100},
        {218, "Sialkot", "Karachi", "SereneAir", "09:00", "11:00", 2.00, 7000, "Scheduled", 0, 100}
    };

    for (int i = 0; i < 18; i++)
    {
        flights[i].priorityScore = CalculatePriority(flights[i]);
        InsertFlight(flights[i]);
        MaxHeapInsert(flights[i]);
    }

    BuildMaxHeap();
    BuildGraph();
    cout << "all 18 test flights loaded successfully. old test data was reset." << endl;
}



double GetFlightFare(int id)
{
    Node* x = SearchFlight(root, id);
    if (x == NULL)
        return 0;
    return x->data.ticketPrice;
}

void BuildGraph()
{
    network.Clear();

    for (int i = 1; i <= heapsize; i++)
    {
        Node* x = SearchFlight(root, heap[i].flightID);

        if (x == NULL)
        {
            cout << "flight " << heap[i].flightID
                << " skipped while building graph: not in BST." << endl;
            continue;
        }

        int source = network.AddAirport(x->data.source);
        int destination = network.AddAirport(x->data.destination);

        if (source != -1 && destination != -1)
            network.AddEdge(x->data.flightID, source, destination);
    }
}

void DisplayNetwork()
{
    if (network.count == 0)
    {
        cout << "network is empty." << endl;
        return;
    }

    cout << endl << "AIRPORT NETWORK" << endl;

    for (int i = 0; i < network.count; i++)
    {
        cout << network.airports[i] << ":" << endl;

        Edge* x = network.head[i];

        if (x == NULL)
            cout << "  no outgoing flights." << endl;

        while (x != NULL)
        {
            cout << "  flight " << x->flightID << " to "
                << network.airports[x->destination] << endl;
            x = x->next;
        }
    }

    cout << "total airports: " << network.count << endl;
}

void ReachableAirports()
{
    string sourceName;
    cout << "enter source airport: ";
    cin >> sourceName;

    int source = network.FindAirport(sourceName);

    if (source == -1)
    {
        cout << "airport not found." << endl;
        return;
    }

    bool visited[maxairports];
    int q[maxairports];
    int front = 0, rear = 0;

    for (int i = 0; i < network.count; i++)
        visited[i] = false;

    visited[source] = true;
    q[rear] = source;
    rear++;

    cout << "reachable airports from " << sourceName << ":" << endl;

    while (front < rear)
    {
        int u = q[front];
        front++;

        Edge* x = network.head[u];

        while (x != NULL)
        {
            int v = x->destination;

            if (!visited[v])
            {
                visited[v] = true;
                q[rear] = v;
                rear++;
                cout << network.airports[v] << endl;
            }

            x = x->next;
        }
    }

    cout << "reachability search completed." << endl;
}

void FewestLegRoute()
{
    string sourceName, destinationName;

    cout << "enter source airport: ";
    cin >> sourceName;
    cout << "enter destination airport: ";
    cin >> destinationName;

    int source = network.FindAirport(sourceName);
    int destination = network.FindAirport(destinationName);

    if (source == -1 || destination == -1)
    {
        cout << "airport not found." << endl;
        return;
    }

    int parent[maxairports];
    int d[maxairports];
    int usedFlight[maxairports];
    int q[maxairports];
    int front = 0, rear = 0;

    for (int i = 0; i < network.count; i++)
    {
        parent[i] = -1;
        d[i] = -1;
        usedFlight[i] = -1;
    }

    d[source] = 0;
    q[rear] = source;
    rear++;

    while (front < rear)
    {
        int u = q[front];
        front++;

        Edge* x = network.head[u];

        while (x != NULL)
        {
            int v = x->destination;

            if (d[v] == -1)
            {
                d[v] = d[u] + 1;
                parent[v] = u;
                usedFlight[v] = x->flightID;
                q[rear] = v;
                rear++;
            }

            x = x->next;
        }
    }

    if (d[destination] == -1)
    {
        cout << "no route available between these airports." << endl;
        return;
    }

    int route[maxairports];
    int count = 0;
    int current = destination;

    while (current != -1)
    {
        route[count] = current;
        count++;
        current = parent[current];
    }

    double totalFare = 0;

    cout << endl << "fewest-leg route:" << endl;

    for (int i = count - 1; i >= 0; i--)
    {
        cout << network.airports[route[i]];

        if (i > 0)
        {
            int flightID = usedFlight[route[i - 1]];
            cout << " --flight " << flightID << "--> ";
            totalFare = totalFare + GetFlightFare(flightID);
        }
    }

    cout << endl << "number of legs: " << d[destination] << endl;
    cout << "total fare: PKR " << totalFare << endl;
}

int dfsPathAirports[5];
int dfsPathFlights[4];
bool dfsVisited[maxairports];
double lowestRouteFare;
int routeCount;

void SearchAllRoutes(int current, int destination, int legs,
    double fare, bool printRoutes)
{
    if (current == destination)
    {
        routeCount++;

        if (!printRoutes && fare < lowestRouteFare)
            lowestRouteFare = fare;

        if (printRoutes)
        {
            cout << endl << "route " << routeCount << ": ";

            for (int i = 0; i <= legs; i++)
            {
                cout << network.airports[dfsPathAirports[i]];

                if (i < legs)
                    cout << " --flight " << dfsPathFlights[i] << "--> ";
            }

            cout << endl << "legs: " << legs << endl;
            cout << "total fare: PKR " << fare << endl;

            if (fare == lowestRouteFare)
                cout << "*** lowest fare route ***" << endl;
        }

        return;
    }

    if (legs == 4)
        return;

    Edge* x = network.head[current];

    while (x != NULL)
    {
        int next = x->destination;

        if (!dfsVisited[next])
        {
            dfsVisited[next] = true;
            dfsPathAirports[legs + 1] = next;
            dfsPathFlights[legs] = x->flightID;

            SearchAllRoutes(next, destination, legs + 1,
                fare + GetFlightFare(x->flightID), printRoutes);

            dfsVisited[next] = false;
        }

        x = x->next;
    }
}

void AllRoutes()
{
    string sourceName, destinationName;

    cout << "enter source airport: ";
    cin >> sourceName;
    cout << "enter destination airport: ";
    cin >> destinationName;

    int source = network.FindAirport(sourceName);
    int destination = network.FindAirport(destinationName);

    if (source == -1 || destination == -1)
    {
        cout << "airport not found." << endl;
        return;
    }

    for (int i = 0; i < network.count; i++)
        dfsVisited[i] = false;

    dfsVisited[source] = true;
    dfsPathAirports[0] = source;
    lowestRouteFare = 999999999;
    routeCount = 0;

    SearchAllRoutes(source, destination, 0, 0, false);

    if (routeCount == 0)
    {
        cout << "no route available between these airports." << endl;
        return;
    }

    for (int i = 0; i < network.count; i++)
        dfsVisited[i] = false;

    dfsVisited[source] = true;
    dfsPathAirports[0] = source;
    routeCount = 0;

    cout << endl << "ALL ROUTES (maximum 4 legs)" << endl;
    SearchAllRoutes(source, destination, 0, 0, true);
}

void RegisterExistingFlight()
{
    int id;
    cout << "enter flight id to register: ";
    cin >> id;

    Node* x = SearchFlight(root, id);

    if (x == NULL)
    {
        cout << "registration rejected: flight ID is not in the BST." << endl;
        return;
    }

    if (SearchHeap(id) != -1)
    {
        cout << "registration rejected: flight is already in the heap." << endl;
        return;
    }

    MaxHeapInsert(x->data);
    BuildGraph();
    SavePriorityFile();
    cout << "flight registered in heap and graph." << endl;
}


void ShowMenu()
{
    cout << endl << "flight management " << endl;
    cout << "PHASE 1 FLIGHT DATABASE (BST)" << endl;
    cout << "1. Add/register new flight" << endl;
    cout << "2. Search flight by ID" << endl;
    cout << "3. Delete flight from database" << endl;
    cout << "4. Display all flights" << endl;
    cout << "5. Search flights by destination" << endl;
    cout << "6. Modify flight status" << endl;
    cout << "7. Save BST records" << endl;
    cout << "8. Load BST records" << endl;
    cout << endl << "PHASE 2 DEPARTURE PRIORITY QUEUE" << endl;
    cout << "9. View next flight" << endl;
    cout << "10. Clear flight from departure queue" << endl;
    cout << "11. Declare emergency" << endl;
    cout << "12. Update delay minutes" << endl;
    cout << "13. Display departure board" << endl;
    cout << "14. Display heap array" << endl;
    cout << "15. Save departure queue" << endl;
    cout << "16. Load departure queue" << endl;
    cout << "17. Load supplied test data" << endl;
    cout << endl << "PHASE 3 AIRPORT NETWORK (GRAPH)" << endl;
    cout << "18. Display network graph" << endl;
    cout << "19. Display reachable airports (BFS)" << endl;
    cout << "20. Find fewest-leg route (BFS)" << endl;
    cout << "21. Display all routes (DFS)" << endl;
    cout << "22. Register existing BST flight in heap" << endl;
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
        case 18:
            DisplayNetwork();
            break;
        case 19:
            ReachableAirports();
            break;
        case 20:
            FewestLegRoute();
            break;
        case 21:
            AllRoutes();
            break;
        case 22:
            RegisterExistingFlight();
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

    ClearTree(root);
    return 0;
}