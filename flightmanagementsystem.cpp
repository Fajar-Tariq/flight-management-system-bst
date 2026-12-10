#include<iostream>
#include<string>
#include<fstream>
using namespace std;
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
    TreeNode(int value, const string& src, const string& dest, const string& carrier, int dep,int dur, int cost) 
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
			cout << "Departure Time: "<< displayTime(result->departure_time);
			cout << endl;
			cout << "Arrival Time: "<< displayTime(result->arrival_time);
			cout << endl;
			int eta = calculateeta(result->departure_time, result->duration);
			cout << "ETA: " << displayTime(eta) << endl;
			cout << "Duration: " << displayTime(result->duration)  << endl;
			cout << "Price: " << result->price << endl;
			cout << "Status: " << result->status;
			cout << endl;
		}
	}


	void insert(int id, const string& src, const string& dest, const string& carrier, int dep,int duration, int cost)
	{
		if (search(id) != nullptr)
		{
			cout << "id already exists:" << id << endl;
			return;
		}
		TreeNode* z = new TreeNode(id, src, dest, carrier, dep,duration, cost);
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
				<< "departure time:"<<displayTime(x->departure_time);
			cout << " " << "arrival time:"<<displayTime(x->arrival_time);
			cout << " " << "duration:" << displayTime(x->duration) << " ";
			cout << "price:" << x->price << " ";
			cout << "status:" << x->status;
			cout << endl;
			cout<<"----------------------------------------------------------------------------------------------------------" << endl;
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
		if(minute<10)
		{
			result += "0";
		}
		result += to_string(minute);
		return result;
		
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

		cout << "Flight Duration: "<<displayTime(result->duration);
		cout << endl;

		cout << "Expected Time of Arrival (ETA):"<<displayTime(eta);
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
			bool leftfound= searchflightbypricerange(x->left, minprice, maxprice);
			bool rightfound= searchflightbypricerange(x->right, minprice, maxprice);
			return found || leftfound || rightfound;
	}
	void updateflightdetails(int id)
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
				cout << "flight updated successfully" << endl;
			}
			else if (choice == 3)
			{
				flight->status = "On-time";
				cout << "flight status updated to On-Time!!" << endl;
			}
			else if (choice == 4)
			{
				deleteNode(id);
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
			}
		}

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
			outputfile << node->flightid << "," << node->source_airport << "," << node->destination_airport << ","
				<< node->airline_name << ",";
			outputfile<< displayTime(node->departure_time) << ","<<displayTime( node->arrival_time )<< ","
				<< displayTime(node->duration) << "," << node->price << ","
				<< node->status<< endl;
			writetofile(node->left, outputfile);
			writetofile(node->right, outputfile);
		}
	}
};


int main()
{
	BST tree;
	tree.loadfromfile();
	int choice;
	int fli_id;
	string src_airport;
	string dest_airport;
	string airline;
	string dep_time;
	//string arr_time;
	string duration;
	int price;
	do
	{
		cout << endl;
		cout << "===========flight management system=============" << endl;
		cout << "1.Insert flight " << endl;
		cout << "2.Delete flight " << endl;
		cout << "3.search flight" << endl;
		cout << "4.Display flights" << endl;
		cout << "5.update flight details:" << endl;
		cout << "6.Save flights to file" << endl;
		cout << "7.Load flights from file" << endl;
		cout << "8.surprise feature" << endl;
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
			cout << "enter price: " ;
			cin >> price;
			int departure = tree.converttime(dep_time);
			int duration_minutes = tree.converttime(duration);
			tree.insert(fli_id, src_airport, dest_airport, airline, departure,duration_minutes, price);
			cout << "flight inserted successfully!!!" << endl;
			break;
		}
		case 2:
		{
			cout << "enter flight id to delete:";
			cin >> fli_id;
			tree.deleteNode(fli_id);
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
			tree.updateflightdetails(fli_id);

			break;
		}
		case 6:
		{
			tree.savetofile();
			cout << "flights saved to file successfully" << endl;
			break;
		}
		case 7:
		{
			tree.loadfromfile();
			cout << "flights loaded from file successfully" << endl;
			break;
		}
		case 8:
		{
			int minprice, maxprice;
			cout << "enter minimum price" << endl;
			cin >> minprice;
			cout << "enter maximum price" << endl;
			cin >> maxprice;
			if (minprice > maxprice)
			{
				cout << "invalid price range" << endl;
			}
			bool found = tree.searchflightbypricerange(tree.root, minprice, maxprice);
			if (!found)
			{
				cout << "no flights found in the given price range!" << endl;
			}
			break;
		}
		case 0:
		{
			cout << "exiting" << endl;
			return 0;
		}
			}
			} while (choice != 0);
}
