#include<iostream>
#include<string>
#include<fstream>
using namespace std;

int convertTime(string time)
{
    int hours = stoi(time.substr(0, 2));
    int minutes = stoi(time.substr(3, 2));

    return (hours * 60) + minutes;
}


struct Flight
{
    int flightid;
    string source_airport;
    string destination_airport;
    string airline_name;

    string departure_time;
    string arrival_time;
    string duration;

    int price;
    string status;

    int delayMinutes;
    int priorityScore;

    Flight()
    {
        flightid = 0;
        source_airport = "";
        destination_airport = "";
        airline_name = "";

        departure_time = "";
        arrival_time = "";
        duration = "";

        price = 0;
        status = "Scheduled";

        delayMinutes = 0;
        priorityScore = 100;
    }

    Flight(int id, string source, string destination, string airline,
        string departure, string arrival, string flightDuration, int cost,
        string flightStatus, int delay)
    {
        flightid = id;
        source_airport = source;
        destination_airport = destination;
        airline_name = airline;

        departure_time = departure;
        arrival_time = arrival;
        duration = flightDuration;

        price = cost;
        status = flightStatus;
        delayMinutes = delay;
        priorityScore = 100;
        if (status == "Scheduled")
        {
            delayMinutes = 0;
            priorityScore = 100;
        }
        else if (status == "Delayed")
        {
            priorityScore = 200 + delayMinutes;
        }
        else if (status == "Emergency")
        {
            priorityScore = 300 + delayMinutes;
        }
    }
};
class MaxHeap
{
private:
    Flight flights[100];
    int size;
public:
    MaxHeap()
    {
        size = 0;
    }

    int searchflight(int id)
    {
        for( int i = 0;i < size;i++)
        {
            if (flights[i].flightid == id)
            {
                return i;
            }
        }
        return -1;
    }
	
	void registerflight(Flight newFlight)
	{
        int index = searchflight(newFlight.flightid);
        if (index != -1)
        {
            cout << "flight id already exists!!" << endl;
            return;
        }
        if (size == 100)
        {
            cout << "departure queue is full!!!" << endl;
            return;
        }
        flights[size] = newFlight;
        index = size;
        size++;
        heapifyup(index);
	}
    void viewNextFlight()
    {
        if (size == 0)
        {
            cout << "Departure queue is empty!" << endl;
            return;
        }

        cout << "Next Flight: " << flights[0].flightid << endl;
        cout << "Priority Score: " << flights[0].priorityScore << endl;
        cout << "Status: " << flights[0].status << endl;
    }
	void clearflightforTakeoff()
	{
        if (size == 0)
        {
            cout << "departure queue is empty" << endl;
            return;
        }
        cout << "Flight " << flights[0].flightid << " has taken off!!!" << endl;
        flights[0] = flights[size - 1];
        size--;
        if (size > 0)
        {
        heapifydown(0);
        }
	}
	void declareEmergency(int id)
	{
        int index = searchflight(id);
        if (index == -1)
        {
            cout << "Flight not found in the departure queue!!" << endl;
            return;
        }
        if (flights[index].status == "Emergency")
        {
            cout << "Flight is already an emergency!!" << endl;
            return;
        }
        flights[index].status = "Emergency";
        flights[index].priorityScore = 300 + flights[index].delayMinutes;
        if (index > 0 && higherpriority(flights[index], flights[(index - 1) / 2]))
        {
            heapifyup(index);
        }
        else
        {
            heapifydown(index);
        }

        cout << "Flight declared as Emergency successfully!" << endl;

	}
	void reportdelay(int id,int delay)
	{
        int index = searchflight(id);
        if (index == -1)
        {
            cout << "Flight not found in departure queue!!" << endl;
            return;
        }
        if (delay < 1)
        {
            cout << "delay must be at least one minute" << endl;
            return;
        }
        if (flights[index].delayMinutes + delay > 99)
        {
            cout << "total delay cannot exceed 99 minutes" << endl;
            return;
        }

        flights[index].delayMinutes = flights[index].delayMinutes + delay;

        if (flights[index].status == "Emergency")
        {
            //cout << "Emergency flight cannot be delayed!!" << endl;
            flights[index].priorityScore = 300 + flights[index].delayMinutes;
            //return;
        }

        else
        {
            flights[index].status = "Delayed";

            flights[index].priorityScore =
                200 + flights[index].delayMinutes;
        }


       
        if (index > 0 && higherpriority(flights[index], flights[(index - 1) / 2]))
        {
            heapifyup(index);
        }
        else
        {
            heapifydown(index);
        }
	}
    bool higherpriority(Flight a, Flight b)
    {
        int timeA = convertTime(a.departure_time);
        int timeB = convertTime(b.departure_time);
        if (a.priorityScore > b.priorityScore)
        {
            return true;
        }
        else if (a.priorityScore < b.priorityScore)
        {
            return false;
        }
        if (timeA < timeB)
        {
            return true;
        }
		else if (timeA > timeB)
		{
			return false;
		}
        if (a.flightid < b.flightid)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    void swapflights(int i, int j)
    {
        Flight temp;
        temp = flights[i];
		flights[i] = flights[j];
		flights[j] = temp;
    }
    void heapifyup(int index)
    {
        while (index > 0)
        {
			int parent = (index - 1) / 2;
            if (higherpriority(flights[index], flights[parent]))
            {
                swapflights(index, parent);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }
    void heapifydown(int index)
    {
        int largest = index;
        int left = (2 * index) + 1;
        int right = (2 * index) + 2;
        if (left < size && higherpriority(flights[left], flights[largest]))
        {
            largest = left;
        }

        if (right < size && higherpriority(flights[right], flights[largest]))
        {
            largest = right;
        }
        
        if (largest != index)
        {
            swapflights(index, largest);
            heapifydown(largest);
        }
    }

    void displaydepartureboard()
    {
        if (size == 0)
        {
            cout << "Departure Queue is Empty" << endl;
            return;
        }

        MaxHeap temp = *this;
        cout << "----Departure Board--------" << endl;
        while (temp.size > 0)
        {
            cout << endl;
            cout << "Flight ID:" << temp.flights[0].flightid << endl;
            cout << "Status:" << temp.flights[0].status << endl;
            cout << "Delay:" << temp.flights[0].delayMinutes << endl;
            cout << "Priority:" << temp.flights[0].priorityScore << endl;

            temp.flights[0] = temp.flights[temp.size - 1];
            temp.size--;

            if (temp.size > 0)
            {
                temp.heapifydown(0);
            }

        }
    }
    void saveToFile()
    {
        ofstream outputFile("priority_flights.txt");

        if (!outputFile)
        {
            cout << "Error opening file!" << endl;
            return;
        }

        for (int i = 0; i < size; i++)
        {
            outputFile << flights[i].flightid << ","
                << flights[i].source_airport << ","
                << flights[i].destination_airport << ","
                << flights[i].airline_name << ","
                << flights[i].departure_time << ","
                << flights[i].arrival_time << ","
                << flights[i].duration << ","
                << flights[i].price << ","
                << flights[i].status << ","
                << flights[i].delayMinutes << endl;
        }

        outputFile.close();

        cout << "Flights saved successfully!" << endl;
    }
    void loadFromFile()
    {
        ifstream inputFile("priority_flights.txt");

        if (!inputFile)
        {
            cout << "File could not be opened!" << endl;
            return;
        }

        if (inputFile.peek() == EOF)
        {
            cout << "File is empty. No flights to load." << endl;
            inputFile.close();
            return;
        }

        size = 0;

        string id, source, destination, airline;
        string departure, arrival, duration, price, status, delay;

        while (getline(inputFile, id, ','))
        {
            if (id == "")
                continue;

            getline(inputFile, source, ',');
            getline(inputFile, destination, ',');
            getline(inputFile, airline, ',');
            getline(inputFile, departure, ',');
            getline(inputFile, arrival, ',');
            getline(inputFile, duration, ',');
            getline(inputFile, price, ',');
            getline(inputFile, status, ',');
            getline(inputFile, delay);

            int flightID = stoi(id);
            int cost = stoi(price);
            int delayMinutes = stoi(delay);

            Flight newFlight(flightID, source, destination, airline,
                departure, arrival, duration, cost, status, delayMinutes);

            registerflight(newFlight);
        }

        inputFile.close();

        cout << "Flights loaded successfully!" << endl;
    }

};
int main()
{
    int choice;
    MaxHeap heap;
    heap.loadFromFile();
    int id, price;
    string departure, arrival, duration;
    int delay;
    int statusChoice;

    string source, destination, airline;
    string departureTime, arrivalTime, durationTime;
    string status;


	do
	{
        cout << "=================RUNWAY MANAGEMENT SYSTEM=====================" << endl;
		cout << "1.register flight:" << endl;
		cout << "2.View next flight:" << endl;
		cout << "3.Clear flight for takeoff:" << endl;
		cout << "4.Declare Emergency:" << endl;
		cout << "5.Report flight delay:" << endl;
		cout << "6.diplay departure board" << endl;
		cout << "0.Exit" << endl;
		cout << "enter your choice" << endl;
		cin >> choice;
        switch (choice)
        {
        case 1:
        {
            cout << "\nEnter Flight ID: ";
            cin >> id;

            cout << "Enter Source Airport: ";
            cin >> source;

            cout << "Enter Destination Airport: ";
            cin >> destination;

            cout << "Enter Airline Name: ";
            cin >> airline;

            cout << "Enter Departure Time (HH:MM): ";
            cin >> departureTime;

            cout << "Enter Arrival Time (HH:MM): ";
            cin >> arrivalTime;

            cout << "Enter Duration (HH:MM): ";
            cin >> durationTime;

            cout << "Enter Ticket Price: ";
            cin >> price;

            cout << "\n1. Scheduled";
            cout << "\n2. Delayed";
            cout << "\nChoose Status: ";
            cin >> statusChoice;
            if (statusChoice == 1)
            {
                status = "Scheduled";
                delay = 0;
            }
            else if (statusChoice == 2)
            {
                status = "Delayed";

                cout << "Enter delay Minutes(0-99): ";
                cin >> delay;
                if (delay < 0 || delay>99)
                {
                    cout << "Invalid delay Minutes" << endl;
                    break;
                }
            }
            else
            {
                cout << "Invalid status choice" << endl;
                break;
            }


            Flight newFlight(id, source, destination, airline,
                departureTime, arrivalTime, durationTime, price, status, delay);

            heap.registerflight(newFlight);

            cout << "Flight registered successfully!" << endl;


            break;
        }
        case 2:
        {
            heap.viewNextFlight();
            break;
        }
        case 3:
        {
            heap.clearflightforTakeoff();
            break;
        }
        case 4:
        { 
            cout << endl;
            cout << "Enter flight id:" << endl;
            cin >> id;

            heap.declareEmergency(id);
            break;
        }
        case 5:
        {
            cout << endl;
            cout << "enter flight id";
            cin >> id;

            cout << "enetr delay Minutes(0-99): ";
            cin >> delay;
            heap.reportdelay(id, delay);
            break;
        }
        case 6:
        {
            heap.displaydepartureboard();
            break;
        }
        case 0:
        {
            heap.saveToFile();
            cout << "exiting" << endl;
            break;
        }
        default:
            cout << "invalid entry" << endl;
        }
	} while (choice != 0);
    return 0;
}