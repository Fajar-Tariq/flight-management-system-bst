# Flight Management System --- Module 1

## Overview

Module 1 implements the flight-record management system using a **Binary
Search Tree (BST)** in C++. Each flight is stored as a node in the tree,
organized by its unique flight ID.

The BST acts as the master collection of flight records. It supports
inserting, searching, displaying, updating, and deleting flight records.

## Features

-   **Insert a flight:** Add a new flight record to the BST. Duplicate
    flight IDs are not allowed.
-   **Search for a flight:** Find a flight using its flight ID.
-   **Display all flights:** Traverse the BST in inorder sequence to
    display records in ascending order of flight ID.
-   **Update flight status:** Change a flight's status according to the
    project rules. A newly inserted flight has the status `Scheduled`,
    and its status can be changed only once.
-   **Cancel a flight:** Remove a cancelled flight from the master BST.
-   **Search by price range:** Find flights whose prices fall within a
    specified range.
-   **Save and load records:** Store flight records in a text file and
    load them when the program starts.

## Flight Record Information

Each flight record stores the following information:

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

## Time Handling

Flight times are entered, saved, and displayed in `HH:MM` format.

Internally, the program converts times into minutes so that it can
calculate arrival times. The arrival time is calculated using the
departure time and flight duration. The displayed and saved format
remains `HH:MM`.

## Flight Status

-   Every newly inserted flight starts with the status `Scheduled`.
-   A flight's status can be changed only once, according to the project
    requirements.
-   A cancelled flight is deleted from the master BST.

## Data Storage

Flight records are stored in `flights.txt` as comma-separated values
(CSV).

The record format is:

``` text
flightID,source,destination,airline,departure,arrival,duration,price,status
```

Example format (sample values only):

``` text
101,Lahore,Karachi,ExampleAir,09:30,11:15,105,15000,Scheduled
```

Make sure the file uses the same field order and value format expected
by the program.

## Data Structure

The project uses a **Binary Search Tree**:

-   Each node represents one flight.
-   The flight ID is used as the BST key.
-   IDs smaller than a node's ID are stored in its left subtree.
-   IDs greater than a node's ID are stored in its right subtree.
-   Inorder traversal displays the flights in ascending order of flight
    ID.

## Requirements

-   A C++ compiler (such as GCC or MinGW).
-   A C++ development environment or terminal.
-   The `flights.txt` data file in the location expected by the program.

## How to Compile and Run

Compile the project source file(s) with your C++ compiler. For a
single-file project, an example GCC command is:

``` bash
g++ main.cpp -o flight_management
```

Run the program:

``` bash
./flight_management
```

On Windows, run:

``` bash
flight_management.exe
```

If your project uses multiple `.cpp` files, include all of them in the
compile command.

## Module Scope

This README describes **Module 1 (BST-based flight management)** only.
Priority-queue/MaxHeap and graph functionality belong to other project
modules and are not included here.
