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
string displayTime(int time)
{
	string result = "";
	int hour = time / 60;
	int minute = time % 60;
	if (hour < 10)
	{
		result += "0";
	}
	result += to_string(hour);
	result += ":";
	if (minute < 10)
	{
		result += "0";
	}
	result += to_string(minute);
	return result;

}

struct Edge {
	int flightid;
	int destination;
	Edge* next;
};

struct Flight
{
	int flightid;
	string source_airport;
	string destination_airport;
	string airline_name;

	int departure_time;
	int arrival_time;
	int duration;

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

		departure_time = 0;
		arrival_time = 0;
		duration = 0;

		price = 0;
		status = "Scheduled";

		delayMinutes = 0;
		priorityScore = 100;
	}

	Flight(int id, string source, string destination, string airline,
		int departure, int arrival, int flightDuration, int cost,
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
		if (status == "Scheduled" || status == "On-time")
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
class graph;
class BST;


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
		for (int i = 0;i < size;i++)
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
	int clearflightforTakeoff()
	{
		if (size == 0)
		{
			cout << "departure queue is empty" << endl;
			return -1;
		}
		int id = flights[0].flightid;

		cout << "Flight " << flights[0].flightid << " has taken off!!!" << endl;
		flights[0] = flights[size - 1];
		size--;
		if (size > 0)
		{
			heapifydown(0);
		}
		return id;
	}
	bool declareEmergency(int id)
	{
		int index = searchflight(id);
		if (index == -1)
		{
			cout << "Flight not found in the departure queue!!" << endl;
			return false;
		}
		if (flights[index].status == "Emergency")
		{
			cout << "Flight is already an emergency!!" << endl;
			return false;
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
		return true;

	}
	bool reportdelay(int id, int delay)
	{
		int index = searchflight(id);
		if (index == -1)
		{
			cout << "Flight not found in departure queue!!" << endl;
			return false;
		}
		if (delay < 1)
		{
			cout << "delay must be at least one minute" << endl;
			return false;
		}
		if (flights[index].delayMinutes + delay > 99)
		{
			cout << "total delay cannot exceed 99 minutes" << endl;
			return false;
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
		return true;
	}
	bool higherpriority(Flight a, Flight b)
	{
		int timeA = a.departure_time;
		int timeB = b.departure_time;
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
	void updateFlight(int id, int departure, int arrival,
		string status, int delay)
	{
		int index = searchflight(id);

		if (index == -1)
		{
			return;
		}
		if (flights[index].status == "Emergency")
		{
			status = "Emergency";
		}

		flights[index].departure_time = departure;
		flights[index].arrival_time = arrival;
		flights[index].status = status;
		flights[index].delayMinutes = delay;

		if (flights[index].status == "Delayed")
		{
			flights[index].priorityScore = 200 + delay;
		}
		else if (flights[index].status == "Emergency")
		{
			flights[index].priorityScore = 300 + delay;
		}
		else
		{
			flights[index].priorityScore = 100;
		}

		if (index > 0 && higherpriority(
			flights[index], flights[(index - 1) / 2]))
		{
			heapifyup(index);
		}
		else
		{
			heapifydown(index);
		}
	}


	bool removeFlight(int id)
	{
		int index = searchflight(id);

		if (index == -1)
		{
			return false;
		}

		flights[index] = flights[size - 1];
		size--;

		if (index < size)
		{
			if (index > 0 && higherpriority(flights[index], flights[(index - 1) / 2]))
			{
				heapifyup(index);
			}
			else
			{
				heapifydown(index);
			}
		}

		return true;
	}

	void buildGraph(graph& graph, BST& tree);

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
			cout << "Destination:" << temp.flights[0].destination_airport << endl;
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
				<< displayTime(flights[i].departure_time) << ","
				<< displayTime(flights[i].arrival_time) << ","
				<< displayTime(flights[i].duration) << ","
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
		cout << "Heap file has data. Starting loading..." << endl;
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
				convertTime(departure),
				convertTime(arrival),
				convertTime(duration),
				cost, status, delayMinutes);

			registerflight(newFlight);
		}

		inputFile.close();

		cout << "Flights loaded successfully!" << endl;
	}

};

struct TreeNode
{
	int flightid;
	string source_airport;
	string destination_airport;
	string airline_name;
	int departure_time;
	int arrival_time;
	int duration;
	string status;
	int price;
	TreeNode* left;
	TreeNode* right;
	TreeNode* p;
	TreeNode(int value, const string& src, const string& dest, const string& carrier, int dep, int dur, int cost)
	{
		flightid = value;
		source_airport = src;
		destination_airport = dest;
		airline_name = carrier;
		departure_time = dep;
		arrival_time = dep + dur;
		if (arrival_time >= 1440)
			arrival_time -= 1440;
		duration = dur;
		price = cost;
		status = "Scheduled";
		left = nullptr;
		right = nullptr;
		p = nullptr;
	}
};
class BST {
public:
	TreeNode* root;
	BST()
	{
		root = nullptr;
	}
	TreeNode* search(int key)
	{
		TreeNode* x = root;
		while (x != nullptr && x->flightid != key)
		{
			if (key < x->flightid)
				x = x->left;
			else
				x = x->right;
		}

		return x;
	}
	void searchflight(int id)
	{
		TreeNode* result = search(id);
		if (result == nullptr)
		{
			cout << "flight id " << id << " does not exist!" << endl;
		}
		else
		{
			cout << "Flight Found!" << endl;

			cout << "Flight ID: " << result->flightid << endl;
			cout << "Source Airport: " << result->source_airport << endl;
			cout << "Destination Airport: " << result->destination_airport << endl;
			cout << "Airline Name: " << result->airline_name << endl;
			cout << "Departure Time: " << displayTime(result->departure_time);
			cout << endl;
			cout << "Arrival Time: " << displayTime(result->arrival_time);
			cout << endl;
			int eta = calculateeta(result->departure_time, result->duration);
			cout << "ETA: " << displayTime(eta) << endl;
			cout << "Duration: " << displayTime(result->duration) << endl;
			cout << "Price: " << result->price << endl;
			cout << "Status: " << result->status;
			cout << endl;
		}
	}


	void insert(int id, const string& src, const string& dest, const string& carrier, int dep, int duration, int cost)
	{
		if (search(id) != nullptr)
		{
			cout << "id already exists:" << id << endl;
			return;
		}
		TreeNode* z = new TreeNode(id, src, dest, carrier, dep, duration, cost);
		TreeNode* y = nullptr;
		TreeNode* x = root;

		while (x != nullptr) {
			y = x;
			if (z->flightid < x->flightid)
				x = x->left;
			else
				x = x->right;
		}
		z->p = y;
		if (y == nullptr)
			root = z;
		else if (z->flightid < y->flightid)
			y->left = z;
		else
			y->right = z;
	}
	TreeNode* minimum(TreeNode* x)
	{
		while (x->left != nullptr)
		{
			x = x->left;
		}
		return x;
	}
	void inorder(TreeNode* x)
	{
		if (x != nullptr) {
			inorder(x->left);
			cout << "flight id:" << x->flightid << " " << "source airport:" << x->source_airport << " " << "destination airport:"
				<< x->destination_airport << " " << "airline:" << x->airline_name << " "
				<< "departure time:" << displayTime(x->departure_time);
			cout << " " << "arrival time:" << displayTime(x->arrival_time);
			cout << " " << "duration:" << displayTime(x->duration) << " ";
			cout << "price:" << x->price << " ";
			cout << "status:" << x->status;
			cout << endl;
			cout << "----------------------------------------------------------------------------------------------------------" << endl;
			inorder(x->right);
		}
	}
	void transplant(TreeNode* u, TreeNode* v)
	{
		if (u->p == nullptr)
		{
			root = v;
		}
		else if (u == u->p->left)
		{
			u->p->left = v;
		}
		else
		{
			u->p->right = v;
		}
		if (v != nullptr)
		{
			v->p = u->p;
		}

	}
	void deleteNode(int key) {
		TreeNode* z = search(key);
		if (z == nullptr) {
			cout << "key not found!" << endl;
			return;
		}

		if (z->left == nullptr)
		{
			transplant(z, z->right);
		}

		else if (z->right == nullptr)
		{
			transplant(z, z->left);
		}

		else {
			TreeNode* y = minimum(z->right);

			if (y->p != z)
			{
				transplant(y, y->right);
				y->right = z->right;
				y->right->p = y;
			}



			transplant(z, y);
			y->left = z->left;
			y->left->p = y;

		}
		delete z;
		cout << "flight deleted successfully" << endl;

	}
	void display()
	{
		if (root == nullptr)
		{
			cout << "No flights available. BST is empty!" << endl;
			return;
		}

		cout << "Inorder traversal: " << endl;
		inorder(root);
		cout << endl;
	}
	int calculateeta(int departure, int duration)
	{
		int eta = departure + duration;
		if (eta >= 1440)
		{
			eta = eta - 1440;
		}
		return eta;
	}

	int converttime(string time)
	{
		int hour = stoi(time.substr(0, 2));
		int minute = stoi(time.substr(3, 2));
		return hour * 60 + minute;
	}
	void calculateFlightDetails(int id)
	{
		TreeNode* result = search(id);

		if (result == nullptr)
		{
			cout << "Flight ID does not exist!" << endl;
			return;
		}

		int eta = calculateeta(result->departure_time, result->duration);

		cout << "Flight ID: " << result->flightid << endl;

		cout << "Flight Duration: " << displayTime(result->duration);
		cout << endl;

		cout << "Expected Time of Arrival (ETA):" << displayTime(eta);
		cout << endl;
		cout << "Status: " << result->status;
		cout << endl;
	}
	bool searchflightbypricerange(TreeNode* x, int minprice, int maxprice)              //SURPRISE FEATURE===================
	{
		if (x == nullptr)
		{
			return false;
		}
		bool found = false;

		if (x->price >= minprice && x->price <= maxprice)
		{
			cout << "flight id:" << x->flightid << " " << "source airport:" << x->source_airport << " " << "destination airport:"
				<< x->destination_airport << " " << "airline:" << x->airline_name << " "
				<< "departure time:" << displayTime(x->departure_time) << " " << "price:" << x->price;
			cout << "-------------------------------------------------------------------------------------------------" << endl;
			found = true;
		}
		bool leftfound = searchflightbypricerange(x->left, minprice, maxprice);
		bool rightfound = searchflightbypricerange(x->right, minprice, maxprice);
		return found || leftfound || rightfound;
	}
	void updateflightdetails(int id, MaxHeap& heap)
	{
		TreeNode* flight = search(id);
		if (flight == nullptr)
		{
			cout << "Flight ID does not exist!" << endl;
			return;
		}
		if (flight->status != "Scheduled")
		{
			cout << "Flight status has already been changed" << endl;
			return;
		}
		cout << "flight found!you can update the status" << endl;
		int choice;
		cout << "choose new flight status:" << endl;
		cout << "1.Delayed" << endl;
		cout << "2.Early" << endl;
		cout << "3.On-time" << endl;
		cout << "4.cancelled" << endl;
		cout << "enter your choice" << endl;
		cin >> choice;
		if (choice == 1)
		{
			int delay;
			cout << "enter delay in minutes" << endl;
			cin >> delay;
			flight->departure_time += delay;
			if (flight->departure_time >= 1440)
			{
				flight->departure_time -= 1440;
			}
			flight->arrival_time = calculateeta(flight->departure_time, flight->duration);
			flight->status = "Delayed";
			heap.updateFlight(id, flight->departure_time, flight->arrival_time, "Delayed", delay);
			cout << "flight status updated to Delayed" << endl;
		}
		else if (choice == 2)
		{
			int early;
			cout << "enter how many minutes early:";
			cin >> early;
			flight->departure_time = flight->departure_time - early;
			if (flight->departure_time < 0)
			{
				flight->departure_time = flight->departure_time + 1440;
			}
			flight->arrival_time = calculateeta(flight->departure_time, flight->duration);
			flight->status = "Early";
			heap.updateFlight(id, flight->departure_time, flight->arrival_time, "Early", 0);
			cout << "flight updated successfully" << endl;
		}
		else if (choice == 3)
		{
			flight->status = "On-time";
			heap.updateFlight(id,
				flight->departure_time,
				flight->arrival_time,
				"On-time",
				0);
			cout << "flight status updated to On-Time!!" << endl;
		}
		else if (choice == 4)
		{
			deleteNode(id);
			heap.removeFlight(id);
			cout << "flight Cancelled successfully!!" << endl;
		}
		else
		{
			cout << "invalid choice" << endl;
		}
	}

	void loadfromfile()
	{
		ifstream inputfile("flights.txt");

		//cout << "File opened: " << inputfile.is_open() << endl;
		//cout << "First character: " << inputfile.peek() << endl;
		if (!inputfile)
		{
			cout << "File could not be opened!" << endl;
			return;
		}
		if (inputfile.peek() == EOF)
		{
			cout << "File is empty. No flights to load." << endl;
			inputfile.close();
			return;
		}


		string id, source, destination, airline;
		string departure, arrival, duration, price, status;

		while (getline(inputfile, id, ','))
		{
			if (id == "")
			{
				continue;
			}
			getline(inputfile, source, ',');
			getline(inputfile, destination, ',');
			getline(inputfile, airline, ',');
			getline(inputfile, departure, ',');
			getline(inputfile, arrival, ',');
			getline(inputfile, duration, ',');
			getline(inputfile, price, ',');
			getline(inputfile, status);

			int flightid = stoi(id);
			int dep = converttime(departure);
			int arr = converttime(arrival);
			int dur = converttime(duration);
			int cost = stoi(price);

			insert(flightid, source, destination, airline,
				dep, dur, cost);
			TreeNode* loadedflight = search(flightid);
			if (loadedflight != nullptr)
			{
				loadedflight->arrival_time = arr;
				loadedflight->status = status;
			}
		}
		cout << "flights loaded successfully!!" << endl;
		inputfile.close();
	}
	void savetofile()
	{
		ofstream outputfile("flights.txt");
		if (!outputfile)
		{
			cout << "file could not be opened for writing!" << endl;
			return;
		}
		writetofile(root, outputfile);
		outputfile.close();
	}
	void writetofile(TreeNode* node, ofstream& outputfile)
	{
		if (node != nullptr)
		{
			writetofile(node->left, outputfile);
			outputfile << node->flightid << "," << node->source_airport << "," << node->destination_airport << ","
				<< node->airline_name << ",";
			outputfile << displayTime(node->departure_time) << "," << displayTime(node->arrival_time) << ","
				<< displayTime(node->duration) << "," << node->price << ","
				<< node->status << endl;
			writetofile(node->right, outputfile);
		}
	}
};

class graph {
private:
	string airports[100];
	Edge* adj[100];
	int vertexcount;
public:
	graph()
	{
		vertexcount = 0;
		for (int i = 0;i < 100;i++)
		{
			adj[i] = nullptr;
		}
	}
	int findairport(string airport)
	{
		for (int i = 0;i < vertexcount;i++)
		{
			if (airports[i] == airport)
			{
				return i;
			}
		}
		return -1;
	}
	void addairport(string name)
	{
		if (findairport(name) != -1)
		{
			return;
		}
		if (vertexcount == 100)
		{
			cout << "maximum airports reached!!" << endl;
			return;
		}
		airports[vertexcount] = name;
		adj[vertexcount] = nullptr;
		vertexcount++;
	}
	void addedge(int id, string source, string destination)
	{
		addairport(source);
		addairport(destination);
		int sourceindex = findairport(source);
		int destinationindex = findairport(destination);
		if (sourceindex == -1 || destinationindex == -1)
		{
			return;
		}
		Edge* newedge = new Edge;
		newedge->flightid = id;
		newedge->destination = destinationindex;
		newedge->next = nullptr;
		Edge* current = adj[sourceindex];
		Edge* previous = nullptr;
		while (current != nullptr && current->flightid < id)
		{
			previous = current;
			current = current->next;
		}
		if (current != nullptr && current->flightid == id)
		{
			delete newedge;
			return;
		}
		newedge->next = current;
		if (previous == nullptr)
		{
			adj[sourceindex] = newedge;
		}
		else
		{
			previous->next = newedge;
		}
	}
	void removeedge(int id)
	{
		for (int i = 0;i < vertexcount;i++)
		{
			Edge* current = adj[i];
			Edge* previous = nullptr;
			while (current != nullptr)
			{
				if (current->flightid == id)
				{
					if (previous == nullptr)
					{
						adj[i] = current->next;
					}
					else
					{
						previous->next = current->next;
					}
					delete current;
					return;
				}
				previous = current;
				current = current->next;
			}

		}
	}
	void displaynetwork()
	{
		if (vertexcount == 0)
		{
			cout << "No airports in the network." << endl;
			return;
		}
		cout << "=============AIRPORT NETWORK=================" << endl;
		for (int i = 0;i < vertexcount;i++)
		{
			cout << endl;
			cout << airports[i] << "--> ";
			Edge* current = adj[i];
			if (current == nullptr)
			{
				cout << "No outgoing flights" << endl;

			}
			while (current != nullptr)
			{
				cout << "[flight id: " << current->flightid << ",destination: " << airports[current->destination] << "]";
				current = current->next;
				if (current != nullptr)
				{
					cout << " --> ";
				}
			}
			cout << endl;
		}
	}
	void displayreachableairports(string source)
	{
		int sourceindex = findairport(source);
		if (sourceindex == -1)
		{
			cout << "Airport not found" << endl;
			return;
		}
		bool visited[100] = { false };
		int queue[100];
		int front = 0;
		int rear = 0;

		visited[sourceindex] = true;
		queue[rear] = sourceindex;
		rear++;
		while (front < rear)
		{
			int currentindex = queue[front];
			front++;

			Edge* current = adj[currentindex];
			while (current != nullptr)
			{
				int destinationindex = current->destination;
				if (visited[destinationindex] == false)
				{
					visited[destinationindex] = true;
					queue[rear] = destinationindex;
					rear++;

					cout << airports[destinationindex] << ",";
				}
				current = current->next;
			}
		}
	}
	void findfewestlegroute(string source, string destination)
	{
		int sourceindex = findairport(source);
		int destinationindex = findairport(destination);

		if (sourceindex == -1 || destinationindex == -1)
		{
			cout << "Airport not found!" << endl;
			return;
		}
		int parent[100];
		int d[100];
		int flightused[100];
		bool visited[100] = { false };

		for (int i = 0;i < vertexcount;i++)
		{
			parent[i] = -1;
			d[i] = -1;
			flightused[i] = -1;
		}
		int queue[100];
		int front = 0;
		int rear = 0;

		visited[sourceindex] = true;
		d[sourceindex] = 0;

		queue[rear] = sourceindex;
		rear++;

		while (front < rear)
		{
			int currentindex = queue[front];
			front++;
			Edge* current = adj[currentindex];
			while (current != nullptr)
			{
				int nextindex = current->destination;
				if (visited[nextindex] == false)
				{
					visited[nextindex] = true;
					parent[nextindex] = currentindex;
					d[nextindex] = d[currentindex] + 1;
					flightused[nextindex] = current->flightid;

					queue[rear] = nextindex;
					rear++;
				}
				current = current->next;
			}
		}
		if (visited[destinationindex] == false)
		{
			cout << "No route available between these airports!" << endl;
			return;
		}

		int path[100];
		int count = 0;

		int current = destinationindex;

		while (current != -1)
		{
			path[count] = current;
			count++;

			current = parent[current];
		}
		cout << "ROUTE: ";
		for (int i = count - 1;i >= 0;i--)
		{
			cout << airports[path[i]];
			if (i > 0)
			{
				cout << " --> ";
			}
		}
		cout << endl;

		cout << "FLIGHTS: ";

		for (int i = 0; i < count - 1; i++)
		{
			cout << flightused[path[count - 2 - i]];

			if (i < count - 2)
			{
				cout << " --> ";
			}
		}

		cout << endl;

		cout << "Number of legs: " << d[destinationindex] << endl;
	}

	void DFS(int currentindex, int destinationindex, bool visited[], int pathairports[], int pathflights[], int pathcount, bool& routefound,BST &tree
	,int bestrouteairports[],int bestrouteflights[],int &bestpathcount,int &lowestfare)
	{
		if (currentindex == destinationindex)
		{
			routefound = true;

			int totalFare = 0;

			// Calculate total fare
			for (int i = 0; i < pathcount - 1; i++)
			{
				TreeNode* flight = tree.search(pathflights[i]);

				if (flight != nullptr)
				{
					totalFare += flight->price;
				}
			}

			// Display route
			cout << "\nRoute: ";

			for (int i = 0; i < pathcount; i++)
			{
				cout << airports[pathairports[i]];

				if (i < pathcount - 1)
					cout << " -> ";
			}

			cout << "\nFlights: ";

			for (int i = 0; i < pathcount - 1; i++)
			{
				cout << pathflights[i];

				if (i < pathcount - 2)
					cout << " -> ";
			}

			cout << "\nNumber of legs: " << pathcount - 1;
			cout << "\nTotal fare: Rs. " << totalFare << endl;

			// Check whether this is the cheapest route
			if (bestpathcount == 0 || totalFare < lowestfare)
			{
				lowestfare = totalFare;
				bestpathcount = pathcount;

				for (int i = 0; i < pathcount; i++)
					bestrouteairports[i] = pathairports[i];

				for (int i = 0; i < pathcount - 1; i++)
					bestrouteflights[i] = pathflights[i];
			}

			return;
		}
		Edge* current = adj[currentindex];
		while (current != nullptr)
		{
			int nextindex = current->destination;

			if (visited[nextindex] == false)
			{
				visited[nextindex] = true;
				pathairports[pathcount] = nextindex;
				pathflights[pathcount - 1] = current->flightid;


				pathcount++;
				DFS(nextindex, destinationindex, visited, pathairports, pathflights, pathcount, routefound,tree,bestrouteairports,bestrouteflights,bestpathcount,lowestfare);
				visited[nextindex] = false;
				pathcount--;
			}
			current = current->next;
		}

	}


	void findallroutes(string source, string destination,BST &tree)
	{
		int sourceindex = findairport(source);
		int destinationindex = findairport(destination);

		if (sourceindex == -1 || destinationindex == -1)
		{
			cout << "Airport not found!" << endl;
			return;
		}

		bool visited[100] = { false };
		int pathairports[100];
		int pathflights[100];
		visited[sourceindex] = true;
		pathairports[0] = sourceindex;
		int pathcount = 1;

		bool routefound = false;
		int bestrouteairports[100];
		int bestrouteflights[100];

		int bestpathcount = 0;
		int lowestfare = 0;

		DFS(sourceindex, destinationindex, visited, pathairports, pathflights, pathcount, routefound,tree,bestrouteairports,bestrouteflights,bestpathcount,lowestfare);
		if (routefound == false)
		{
			cout << "NO ROUTE AVALIABLE" << endl;
		}
		else
		{
			cout << "\n===== LOWEST FARE ROUTE =====" << endl;

			for (int i = 0; i < bestpathcount; i++)
			{
				cout << airports[bestrouteairports[i]];

				if (i < bestpathcount - 1)
					cout << " -> ";
			}

			cout << "\nFlights: ";

			for (int i = 0; i < bestpathcount - 1; i++)
			{
				cout << bestrouteflights[i];

				if (i < bestpathcount - 2)
					cout << " -> ";
			}

			cout << "\nTotal fare: Rs. " << lowestfare << endl;
		}
	}



};


void MaxHeap::buildGraph(graph& g, BST& tree)
{
	for (int i = 0; i < size; i++)
	{
		int id = flights[i].flightid;

		TreeNode* flight = tree.search(id);

		if (flight != nullptr)
		{
			g.addedge(id, flight->source_airport,
				flight->destination_airport);
		}
	}
}






int main() //============================================================================================================================
{
    BST tree;
    tree.loadfromfile();
    MaxHeap heap;
	heap.loadFromFile();
	graph graph;
	heap.buildGraph(graph, tree);
	int choice;
	int fli_id;
	string src_airport;
	string dest_airport;
	string airline;
	string dep_time;
	//string arr_time;
	string duration;
	int price;
	heap.saveToFile();
	do
	{
		cout << endl;
		cout << "===========flight management system=============" << endl;
		cout << "1.Insert flight " << endl;
		cout << "2.Delete flight " << endl;
		cout << "3.search flight" << endl;
		cout << "4.Display flights" << endl;
		cout << "5.update flight details:" << endl;
		cout << "6.surprise feature" << endl;
		cout << "===============RUNWAY SYSTEM=========" << endl;
		cout << "7.Clear flight for TakeOff" << endl;
		cout << "8.Report Delay" << endl;
		cout << "9.declare Emergency" << endl;
		cout << "10.View next flight" << endl;
		cout << "11.Display departure board" << endl;
		cout << "12.register flight in departure queue" << endl;
		cout << "==============AIRPORT NETWORK AND ROUTES===============" << endl;
		cout << "13.Add Airport" << endl;
		cout << "14.Display Airport Network" << endl;
		cout << "15.Display Reachable Airports" << endl;
		cout << "16.Find Route with Fewest Legs" << endl;
		cout << "17.Find All Routes and Cheapest Route" << endl;
		cout << "0.Exit" << endl;
		cout << "enter your choice" << endl;
		cin >> choice;
		switch (choice)
		{
		case 1:
		{
			cout << "enter flight id to insert:";
			cin >> fli_id;
			if (tree.search(fli_id) != nullptr)
			{
				cout << "flight id already exists" << endl;
				break;
			}
			cout << "enter source airport: ";
			cin >> src_airport;
			cout << "enter destination airport: ";
			cin >> dest_airport;
			cout << "enter airline: ";
			cin >> airline;
			cout << "enter departure time(HH:MM):";
			cin >> dep_time;
			cout << "enter flight duration(HH:MM):";
			cin >> duration;
			cout << "enter price: ";
			cin >> price;

			int departure = tree.converttime(dep_time);
			int duration_minutes = tree.converttime(duration);
			tree.insert(fli_id, src_airport, dest_airport, airline, departure, duration_minutes, price);
			cout << "flight inserted successfully!!!" << endl;
			tree.savetofile();
			break;
		}
		case 2:
		{
			cout << "enter flight id to delete:";
			cin >> fli_id;
			if (tree.search(fli_id) == nullptr)
			{
				cout << "flight not found" << endl;
				return 0;
			}
			heap.removeFlight(fli_id);
			graph.removeedge(fli_id);
			tree.deleteNode(fli_id);
			tree.savetofile();
			heap.saveToFile();
			break;
		}
		case 3:
		{
			cout << "enter id to search" << endl;
			cin >> fli_id;
			tree.searchflight(fli_id);
			break;
		}
		case 4:
		{
			tree.display();
			break;
		}
		case 5:
		{
			cout << "enter flight id" << endl;
			cin >> fli_id;
			bool flightExisted = (tree.search(fli_id) != nullptr);

			tree.updateflightdetails(fli_id, heap);

			if (flightExisted && tree.search(fli_id) == nullptr)
			{
				graph.removeedge(fli_id);
			}
			tree.savetofile();
			heap.saveToFile();
			break;
		}

		case 6:
		{
			int minprice, maxprice;
			cout << "enter minimum price" << endl;
			cin >> minprice;
			cout << "enter maximum price" << endl;
			cin >> maxprice;
			if (minprice > maxprice)
			{
				cout << "invalid price range" << endl;
				break;
			}
			bool found = tree.searchflightbypricerange(tree.root, minprice, maxprice);
			if (!found)
			{
				cout << "no flights found in the given price range!" << endl;
			}
			break;
		}
		case 7:
		{
			int clearedID = heap.clearflightforTakeoff();

			if (clearedID != -1)
			{
				graph.removeedge(clearedID);
				heap.saveToFile();
			}

			break;
		}
		case 8:
		{
			int delay;
			cout << "enter flight id:";
			cin >> fli_id;
			cout << "enter delay minutes";
			cin >> delay;
			if (heap.reportdelay(fli_id, delay))
			{
				TreeNode* flight = tree.search(fli_id);
				if (flight != nullptr)
				{
					flight->departure_time += delay;
					if (flight->departure_time >= 1440)
					{
						flight->departure_time -= 1440;
					}
					flight->arrival_time = tree.calculateeta(flight->departure_time, flight->duration);

					if (flight->status != "Emergency")
					{
						flight->status = "Delayed";
					}
				}
				tree.savetofile();
				heap.saveToFile();
			}
			break;
		}
		case 9:
		{
			cout << "enter flight id:";
			cin >> fli_id;
			if (heap.declareEmergency(fli_id))
			{
				TreeNode* flight = tree.search(fli_id);
				if (flight != nullptr)
				{
					flight->status = "Emergency";
				}
				tree.savetofile();
				heap.saveToFile();
			}
			break;
		}
		case 10:
		{
			heap.viewNextFlight();
			break;
		}
		case 11:
		{
			heap.displaydepartureboard();
			break;
		}
		case 12:
		{
			cout << "Enter flight ID to register in departure queue: ";
			cin >> fli_id;

			if (heap.searchflight(fli_id) != -1)
			{
				cout << "Flight already registered in departure queue!" << endl;
			}
			else
			{
				TreeNode* flight = tree.search(fli_id);

				if (flight == nullptr)
				{
					cout << "Flight does not exist in BST!" << endl;
					break;
				}



				string status;
				int delay = 0;
				int statuschoice;

				cout << "Select flight status:" << endl;
				cout << "1. Scheduled" << endl;
				cout << "2. Delayed" << endl;
				cout << "Enter choice: ";
				cin >> statuschoice;

				if (choice == 1)
				{
					status = "Scheduled";
				}
				else if (statuschoice == 2)
				{
					status = "Delayed";
					cout << "Enter delay minutes(1-99): ";
					cin >> delay;
					if (delay < 1 || delay>99)
					{
						cout << "invalid entry" << endl;
						break;
					}
				}
				else
				{
					cout << "Invalid choice!" << endl;
					break;
				}

				Flight newFlight(flight->flightid,
					flight->source_airport,
					flight->destination_airport,
					flight->airline_name,
					flight->departure_time,
					flight->arrival_time,
					flight->duration,
					flight->price,
					status,
					delay);

				heap.registerflight(newFlight);

				if (heap.searchflight(fli_id) != -1)
				{
					cout << "Flight Registered Successfully!" << endl;

					graph.addedge(fli_id,
						flight->source_airport,
						flight->destination_airport);
				}
				else
				{
					cout << "Flight registration failed!" << endl;
				}
			}
			heap.saveToFile();

			break;
		}
		case 0:
		{
			cout << "exiting" << endl;
			return 0;
		}
		case 13:
		{
			string airport;
			cout << "Enter airport name";
			cin >> airport;
			graph.addairport(airport);
			break;
		}
		case 14:
		{
			graph.displaynetwork();
			break;	
		}
		case 15:
		{
			string source;
			cout << "Enter source airport: ";
			cin >> source;
			graph.displayreachableairports(source);
			break;
		}
		case 16:
		{
			string source, destination;
			cout << "Enter source airport: ";
			cin >> source;
			cout << "Enter destination airport: ";
			cin >> destination;
			graph.findfewestlegroute(source, destination);
			break;
		}
		case 17:
		{
			string source, destination;
			cout << "Enter source airport: ";
			cin >> source;
			cout << "Enter destination airport: ";
			cin >> destination;
			graph.findallroutes(source,destination,tree);
			break;
		}
		}
	} while (choice != 0);
	return 0;
}
