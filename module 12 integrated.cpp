
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int maxflights = 220;
const int maxcleared = 1000;

struct Flight
{
    int flightid;
    string source;
    string destination;
    string airline;
    string departuretime;
    double duration;
    string status;
    int delayminutes;
    int priorityscore;
};

Flight heap[maxflights + 1];
int heapsize = 0;

int clearedids[maxcleared];
int clearedcount = 0;

int calculatepriority(Flight flight)
{
    int basepriority = 100;

    if (flight.status == "delayed")
        basepriority = 200;
    else if (flight.status == "emergency")
        basepriority = 300;

    return basepriority + flight.delayminutes;
}

bool higherpriority(Flight a, Flight b)
{
    if (a.priorityscore != b.priorityscore)
        return a.priorityscore > b.priorityscore;

    if (a.departuretime != b.departuretime)
        return a.departuretime < b.departuretime;

    return a.flightid < b.flightid;
}



void maxheapify(Flight arr[], int count, int i)
{
    int left = 2 * i;
    int right = 2 * i + 1;
    int largest = i;

    if (left <= count && higherpriority(arr[left], arr[largest]))
        largest = left;

    if (right <= count && higherpriority(arr[right], arr[largest]))
        largest = right;

    if (largest != i)
    {
        Flight temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        maxheapify(arr, count, largest);
    }
}

void buildmaxheap()
{
    for (int i = heapsize / 2; i >= 1; i--)
        maxheapify(heap, heapsize, i);
}

void heapincreasekey(int i)
{
    while (i > 1)
    {
        int parent = i / 2;

        if (higherpriority(heap[i], heap[parent]))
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

void maxheapinsert(Flight flight)
{
    if (heapsize >= maxflights)
    {
        cout << "departure queue is full." << endl;
        return;
    }

    flight.priorityscore = calculatepriority(flight);

    heapsize++;
    heap[heapsize] = flight;

    heapincreasekey(heapsize);
}

int searchflight(int id)
{
    for (int i = 1; i <= heapsize; i++)
    {
        if (heap[i].flightid == id)
            return i;
    }

    return -1;
}

bool wascleared(int id)
{
    for (int i = 0; i < clearedcount; i++)
    {
        if (clearedids[i] == id)
            return true;
    }

    return false;
}

void addclearedid(int id)
{
    if (!wascleared(id) && clearedcount < maxcleared)
    {
        clearedids[clearedcount] = id;
        clearedcount++;
    }
}

void restoreheap(int i)
{
    if (i < 1 || i > heapsize)
        return;

    if (i > 1 && higherpriority(heap[i], heap[i / 2]))
        heapincreasekey(i);
    else
        maxheapify(heap, heapsize, i);
}

bool validtime(string time)
{
    if (time.length() != 5)
        return false;

    if (time[2] != ':')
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

bool validdelay(int delay)
{
    return delay >= 0 && delay <= 99;
}

void displayflight(Flight flight)
{
    cout << "flight id: " << flight.flightid << endl;
 //   cout << "source: " << flight.source << endl;
 //   cout << "destination: " << flight.destination << endl;
  //  cout << "airline: " << flight.airline << endl;
    cout << "departure time: " << flight.departuretime << endl;
    cout << "duration: " << flight.duration << endl;
    cout << "status: " << flight.status << endl;
    cout << "delay: " << flight.delayminutes << " minutes" << endl;
    cout << "priority score: " << flight.priorityscore << endl;
}

void registerflight()
{
    Flight flight;

    if (heapsize >= maxflights)
    {
        cout << "departure queue is full." << endl;
        return;
    }

    cout << "enter flight id: ";
    cin >> flight.flightid;

    if (searchflight(flight.flightid) != -1 ||
        wascleared(flight.flightid))
    {
        cout << "flight id already exists or was cleared." << endl;
        return;
    }

//    cout << "enter source: ";
 //   cin >> flight.source;

//    cout << "enter destination: ";
 //   cin >> flight.destination;

//    cout << "enter airline: ";
 //   cin >> flight.airline;

    cout << "enter departure time (hh:mm): ";
    cin >> flight.departuretime;

    cout << "enter duration: ";
    cin >> flight.duration;

    cout << "enter status (scheduled/delayed): ";
    cin >> flight.status;

    cout << "enter delay minutes (0-99): ";
    cin >> flight.delayminutes;

    if (!validtime(flight.departuretime))
    {
        cout << "invalid time." << endl;
        return;
    }

    if (flight.duration <= 0)
    {
        cout << "duration must be greater than 0." << endl;
        return;
    }

    if (!validdelay(flight.delayminutes))
    {
        cout << "delay must be between 0 and 99." << endl;
        return;
    }

    if (flight.status != "scheduled" &&
        flight.status != "delayed")
    {
        cout << "invalid status." << endl;
        return;
    }

    if (flight.status == "scheduled")
        flight.delayminutes = 0;

    maxheapinsert(flight);

    cout << "flight registered successfully." << endl;
}

void viewnextflight()
{
    if (heapsize == 0)
    {
        cout << "departure queue is empty." << endl;
        return;
    }

    cout << "\nnext flight to depart:\n";
    displayflight(heap[1]);
}

void clearflight()
{
    int id;

    cout << "enter flight id to clear: ";
    cin >> id;

    int index = searchflight(id);

    if (index == -1)
    {
        cout << "flight not found." << endl;
        return;
    }

    addclearedid(id);

    heap[index] = heap[heapsize];
    heapsize--;
   
 if (index <= heapsize)
        restoreheap(index);

    cout << "flight cleared successfully." << endl;
}
void declareemergency()
{
    int id, delay;

    cout << "enter flight id: ";
    cin >> id;

    int index = searchflight(id);

    if (index == -1)
    {
        cout << "flight not found." << endl;
        return;
    }

    if (heap[index].status == "emergency")
    {
        cout << "flight is already an emergency." << endl;
        return;
    }

    cout << "enter delay minutes (0-99): ";
    cin >> delay;

    if (!validdelay(delay))
    {
        cout << "invalid delay." << endl;
        return;
    }

    heap[index].status = "emergency";
    heap[index].delayminutes = delay;
    heap[index].priorityscore = calculatepriority(heap[index]);

    restoreheap(index);

    cout << "flight declared as emergency." << endl;
}

void updatedelay()
{
    int id, delay;

    cout << "enter flight id: ";
    cin >> id;

    int index = searchflight(id);

    if (index == -1)
    {
        cout << "flight not found in departure queue." << endl;
        return;
    }

    cout << "enter new delay minutes (0-99): ";
    cin >> delay;

    if (!validdelay(delay))
    {
        cout << "invalid delay." << endl;
        return;
    }

    heap[index].delayminutes = delay;

    if (heap[index].status == "scheduled" && delay > 0)
        heap[index].status = "delayed";

    if (heap[index].status == "scheduled")
        heap[index].delayminutes = 0;

    heap[index].priorityscore = calculatepriority(heap[index]);

    restoreheap(index);

    cout << "delay updated successfully." << endl;

    index = searchflight(id);

    if (index != -1)
        cout << "new priority: " << heap[index].priorityscore << endl;
}

void printflight(Flight flight, int number)
{
    cout << number << ". "
        << "id: " << flight.flightid
        << " | " << flight.source
        << " to " << flight.destination
        << " | " << flight.airline
        << " | departure: " << flight.departuretime
        << " | status: " << flight.status
        << " | delay: " << flight.delayminutes
        << " | priority: " << flight.priorityscore << endl;
}

void displayboard()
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

    cout << "\ndeparture board highest priority first\n";

    int number = 1;

    while (tempsize > 0)
    {
        printflight(tempheap[1], number);

        tempheap[1] = tempheap[tempsize];
        tempsize--;

        if (tempsize > 0)
            maxheapify(tempheap, tempsize, 1);

        number++;
    }

    cout << "original heap has not changed." << endl;
}

void displayheap()
{
    if (heapsize == 0)
    {
        cout << "departure queue is empty." << endl;
        return;
    }

    cout << "\ncurrent heap array:\n";

    for (int i = 1; i <= heapsize; i++)
    {
        cout << "index " << i
            << ": flight " << heap[i].flightid
            << ", priority " << heap[i].priorityscore << endl;
    }
}

void savetofile()
{
    ofstream file("priority_flights.txt");

    if (!file)
    {
        cout << "file cannot be opened." << endl;
        return;
    }

    for (int i = 1; i <= heapsize; i++)
    {
        file << heap[i].flightid << " "
            << heap[i].source << " "
            << heap[i].destination << " "
            << heap[i].airline << " "
            << heap[i].departuretime << " "
            << heap[i].duration << " "
            << heap[i].status << " "
            << heap[i].delayminutes << endl;
    }

    file.close();

    cout << "flights saved successfully." << endl;
}
void loadfromfile()
{
    ifstream file("priority_flights.txt");

    if (!file)
        return;

    heapsize = 0;

    Flight flight;

    while (file >> flight.flightid
        >> flight.source
        >> flight.destination
        >> flight.airline
        >> flight.departuretime
        >> flight.duration
        >> flight.status
        >> flight.delayminutes)
    {
        if (flight.status == "scheduled")
            flight.delayminutes = 0;

        flight.priorityscore = calculatepriority(flight);

        if (heapsize < maxflights &&
            searchflight(flight.flightid) == -1 &&
            (flight.status == "scheduled" ||
                flight.status == "delayed" ||
                flight.status == "emergency") &&
            validdelay(flight.delayminutes) &&
            validtime(flight.departuretime) &&
            flight.duration > 0)
        {
            maxheapinsert(flight);
        }
    }

    file.close();

    cout << "flights loaded successfully." << endl;
}

void loadtestdata()
{
    heapsize = 0;
    clearedcount = 0;

    Flight flights[6] =
    {
        {201, "lahore", "karachi", "pia", "09:30", 1.75, "scheduled", 0, 100},
        {202, "karachi", "islamabad", "airblue", "08:00", 2.00, "scheduled", 0, 100},
        {203, "islamabad", "lahore", "sereneair", "10:15", 1.00, "delayed", 20, 220},
        {204, "lahore", "skardu", "pia", "11:00", 1.25, "scheduled", 0, 100},
        {205, "multan", "karachi", "pia", "07:45", 1.75, "delayed", 35, 235},
        {206, "karachi", "lahore", "airsial", "09:00", 1.75, "delayed", 10, 210}
    };

    for (int i = 0; i < 6; i++)
    {
        flights[i].priorityscore = calculatepriority(flights[i]);
        heapsize++;
        heap[heapsize] = flights[i];
    }

    buildmaxheap();

    cout << "test flights loaded successfully." << endl;
}

void showmenu()
{
    cout << "\nflight management queue:\n";
    cout << "1. register flight\n";
    cout << "2. view next flight\n";
    cout << "3. clear flight\n";
    cout << "4. declare emergency\n";
    cout << "5. update delay\n";
    cout << "6. display departure board\n";
    cout << "7. save flights\n";
    cout << "8. load flights\n";
    cout << "9. display heap array\n";
    cout << "10. load test flights\n";
    cout << "0. save and exit\n";
    cout << "enter choice: ";
}

int main()
{
    int choice;

    loadfromfile();

    do
    {
        showmenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            registerflight();
            break;

        case 2:
            viewnextflight();
            break;

        case 3:
            clearflight();
            break;

        case 4:
            declareemergency();
            break;

        case 5:
            updatedelay();
            break;

        case 6:
            displayboard();
            break;

        case 7:
            savetofile();
            break;

        case 8:
            loadfromfile();
            break;

        case 9:
            displayheap();
            break;

        case 10:
            loadtestdata();
            break;

        case 0:
            savetofile();
            cout << "program ended." << endl;
            break;

        default:
            cout << "invalid choice." << endl;
        }

    } while (choice != 0);

    return 0;
}
