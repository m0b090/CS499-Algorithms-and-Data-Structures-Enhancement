# CS 499 – Algorithms and Data Structures Enhancement

## Project Overview

This project is an enhanced version of my ABCU Advising application originally developed in CS 300. The application was written in C++ and was designed to help academic advisors retrieve course information, view prerequisites, and display courses in alphanumeric order.

While the original application met its requirements, its functionality was limited. I wanted to improve search efficiency and expand the application beyond simply retrieving course information by introducing algorithms that could analyze prerequisite relationships.

## Repository Organization

- **originalCS300:** Contains the original application developed in CS 300.
- **enhancementTwoCS300:** Contains the enhanced application developed for my CS 499 Computer Science Capstone.

## Enhancements

- Implemented a hash table for more efficient course searches.
- Retained the binary search tree for displaying courses in alphanumeric order.
- Implemented a directed graph to represent prerequisite relationships.
- Added cycle detection to identify circular prerequisites.
- Implemented topological sorting to determine a valid order in which courses can be completed.
- Added a performance comparison between binary search tree and hash table searches.
- Improved input validation, file selection, and menu navigation.

## Algorithms and Data Structures

Rather than replacing the original binary search tree entirely, I chose to incorporate additional data structures based on the functionality I wanted to introduce.

| **Algorithm or Data Structure** | **Purpose** |
| --- | --- |
| Binary Search Tree | Displays courses in alphanumeric order. |
| Hash Table | Provides more efficient course searches. |
| Directed Graph | Represents relationships between courses and their prerequisites. |
| Cycle Detection | Identifies circular prerequisite relationships. |
| Topological Sort | Determines a valid order in which courses can be completed. |

## Search Performance

One of the goals of this enhancement was to improve search efficiency while retaining the functionality of the original binary search tree.
I implemented a performance comparison within the application to demonstrate the difference in search execution times between the two data structures. While the difference may not be particularly noticeable with a small course catalog, it becomes more relevant as the number of courses increases.

## Testing

Three CSV datasets were used to test the functionality of the enhanced application.

- **Original Course Dataset:** Used to verify standard application functionality.
- **Test_Circular_Prerequisites.csv:** Used to verify that the application correctly identifies circular prerequisites.
- **Test_Missing_Prerequisites.csv:** Used to verify how the application handles missing prerequisite courses.

## Technologies Used

- C++17
- C++ Standard Template Library (STL)
- Visual Studio 2022
- Git and GitHub

## Course Outcomes

This enhancement demonstrates my ability to evaluate the strengths and limitations of different data structures, implement algorithms to solve practical problems, and make design decisions with performance and functionality in mind.

## Author

Michael Burch

Southern New Hampshire University

CS 499 – Computer Science Capstone
