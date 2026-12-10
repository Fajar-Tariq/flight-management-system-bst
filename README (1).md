# Flight Management System

## Project Overview

The Flight Management System is a C++ project that manages flight
records and airport connectivity using three data-structure modules:

1.  **Module 1 --- Binary Search Tree (BST):** Stores and manages the
    main flight records.
2.  **Module 2 --- Max Heap:** Manages flight priority and departure
    operations.
3.  **Module 3 --- Graph:** Represents airport connections and helps
    identify reachable airports.

The modules work together, while each data structure has its own
responsibility.

------------------------------------------------------------------------

## Modules

### Module 1: Flight Management Using a Binary Search Tree

The first module uses a **Binary Search Tree (BST)** to maintain the
master collection of flight records. Each node represents a flight, and
the flight ID is used as the key.

#### Main features

-   Insert a new flight into the BST.
-   Prevent duplicate flight IDs.
-   Search for a flight using its ID.
-   Display all flights using inorder traversal (ascending flight ID).
-   Update a flight's status according to the project rules.
-   Cancel a flight by removing it from the master BST.
-   Search for flights within a given price range.
-   Save flight records to a file and load them when the program starts.

#### Flight information

Each flight record contains:

  Field         Description
  ------------- ----------------------------------
  Flight ID     Unique identifier for the flight
  Source        Departure airport
  Destination   Arrival airport
  Airline       Airline operating the flight
  Departure     Scheduled departure time
  Arrival       Calculated arrival time
  Duration      Flight duration
  Price         Flight ticket price
  Status        Current flight status

#### Time handling

Flight times are stored and displayed in `HH:MM` format. The program
converts times into minutes internally to calculate arrival times using
the departure time and flight duration.

#### Flight status rules

-   A newly inserted flight starts with the status `Scheduled`.
-   A flight's status can be changed only once, according to the project
    requirements.
-   A cancelled flight is removed from the master BST.

#### File storage

The BST flight records are stored in `flights.txt` using comma-separated
values (CSV).

``` text
flightID,source,destination,airline,departure,arrival,duration,price,status
```

Example format (sample values only):

``` text
101,Lahore,Karachi,ExampleAir,09:30,11:15,105,15000,Scheduled
```

------------------------------------------------------------------------

### Module 2: Flight Priority Management Using a Max Heap

The second module uses an **array-based Max Heap** to manage flights
according to their priority.

Only flights that already exist in the BST master records should be
registered in the priority queue. Registering a flight in the BST does
not automatically add it to the heap.

#### Main features

-   Register an existing BST flight in the Max Heap.
-   Assign a priority based on the flight's status.
-   View the next flight without removing it from the heap.
-   Clear a flight for takeoff.
-   Declare a flight as an emergency.
-   Report a delay for a flight.
-   Display the departure board using a temporary copy of the heap.
-   Remove a flight from the heap when required, such as when a flight
    is cancelled in the master BST.
-   Save and load priority-queue records using a separate file.

#### Priority rules

The heap uses a priority score to determine which flight should be
handled first.

  Flight status                Priority score
  --------------------- ---------------------
  Scheduled / On-time                     100
  Delayed                 200 + delay minutes
  Emergency               300 + delay minutes

A higher score means a higher priority.

When priority scores are equal, the heap uses additional comparison
rules:

1.  Earlier departure time gets higher priority.
2.  If departure times are also equal, the lower flight ID gets higher
    priority.

#### Delay and emergency handling

-   A delay report updates the flight's delay information and priority.
-   An emergency flight retains its emergency status when its delay is
    updated.
-   An emergency flight receives the highest priority category.
-   Clearing a flight removes it from the priority queue; it does not
    automatically delete the flight from the BST master records.

#### File storage

Priority-queue information is stored separately in
`priority_flights.txt`.

------------------------------------------------------------------------

### Module 3: Airport Connectivity Using a Graph

The third module uses a **Graph** to represent connections between
airports through flights.

Airports are represented as vertices (nodes), and flights are
represented as edges connecting their source and destination airports.
Each edge stores the associated flight ID and destination airport
information.

#### Main features

-   Add airports as graph vertices.
-   Add flight connections as graph edges.
-   Associate graph connections with flight records stored in the BST.
-   Build graph connections using flights registered in the Max Heap.
-   Search for an airport.
-   Display airports reachable from a selected source airport using
    Breadth-First Search (BFS).

#### Building the graph

The graph is connected to the other modules through the flight records:

1.  The BST stores the complete flight information, including source and
    destination airports.
2.  The Max Heap contains flights registered for priority management.
3.  The graph-building process checks the flight IDs in the heap against
    the BST.
4.  If a matching flight is found, its source and destination airports
    are used to create a graph connection.
5.  If the flight ID is not found in the BST, that connection is
    skipped.

#### Finding reachable airports

The graph uses **Breadth-First Search (BFS)** to find airports reachable
from a selected source airport.

BFS uses: - A queue to process airports. - A visited array to avoid
visiting the same airport more than once. - Graph edges to discover
connected airports.

If the source airport does not exist in the graph, the program reports
that the airport was not found.

------------------------------------------------------------------------

## How the Modules Work Together

The three modules have different roles:

  Module     Data structure       Main responsibility
  ---------- -------------------- ------------------------------------------
  Module 1   Binary Search Tree   Master flight records
  Module 2   Max Heap             Flight priority and departure management
  Module 3   Graph                Airport connectivity and reachability

### Overall workflow

1.  Add and manage flight records in the BST.
2.  Register selected flights from the BST in the Max Heap.
3.  Manage flight priorities, delays, emergencies, and takeoff clearance
    through the heap.
4.  Build graph connections using registered heap flights and their
    corresponding BST records.
5.  Use BFS to find airports reachable from a selected airport.

The BST remains the master source of flight information. The heap
manages operational priority, while the graph represents airport
connectivity.

------------------------------------------------------------------------

## Technologies and Concepts Used

-   **Language:** C++
-   **File handling:** `fstream`
-   **Strings:** `string`
-   **Module 1:** Binary Search Tree
-   **Module 2:** Array-based Max Heap
-   **Module 3:** Graph and Breadth-First Search (BFS)
-   **Time conversion:** `HH:MM` to minutes and minutes to `HH:MM`

------------------------------------------------------------------------

## Requirements

-   A C++ compiler such as GCC or MinGW.
-   A C++ development environment or terminal.
-   The project source files.
-   The required data files in the locations expected by the program.

## Compilation and Execution

For a project containing multiple C++ source files, compile all required
`.cpp` files together. For example:

``` bash
g++ main.cpp BST.cpp MaxHeap.cpp Graph.cpp -o flight_management
```

The filenames above are examples. Replace them with the actual filenames
used in your project.

Run on Linux or macOS:

``` bash
./flight_management
```

Run on Windows:

``` bash
flight_management.exe
```

------------------------------------------------------------------------

## Project Summary

This project demonstrates how multiple data structures can be integrated
into one practical application:

-   The **BST** organizes and manages flight records.
-   The **Max Heap** handles flight priority and departure operations.
-   The **Graph** models airport connections and uses BFS to determine
    reachability.

Together, these modules form a Flight Management System that
demonstrates the practical use of data structures and file handling in
C++.
