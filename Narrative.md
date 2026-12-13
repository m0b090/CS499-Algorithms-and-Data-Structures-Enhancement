
# Algorithms and Data Structures Enhancement

## ABCU Advising System

### Artifact

For the second enhancement, I chose the ABCU Advising program that I originally developed in CS-300. The application was written in C++ and was designed to help academic advisors retrieve course information, view prerequisites, and display courses in alphanumeric order. The original program used a binary search tree to store and search for courses, along with vectors to manage prerequisite information.

### Justification

I chose this project to demonstrate a better understanding of algorithms and data structures than I had when I originally completed CS-300. While the original application met the requirements, its functionality was limited. It could tell an advisor what prerequisites a course required, but it couldn’t determine whether those requirements were valid or suggest an order in which courses should be completed. I wanted to expand on those capabilities, while also exploring whether a different approach to searching could improve performance.

I decided to keep the original binary search tree for displaying courses in order, but included a hash table for retrieving individual courses. Rather than replacing one structure entirely, I wanted to take advantage of what each could offer. I also included a performance comparison to measure the difference between them. In one of my tests, the hash table completed the same searches approximately 3.4 times faster than the binary search tree. The hash table offers O(1) average lookup time, compared to O(log n) for a balanced binary search tree.

The more significant change involved how the program handles prerequisites. I used a directed graph to represent the relationships between courses, along with depth first search to detect circular dependencies. I also implemented topological sorting to produce a valid course completion order. The application can now do more than display prerequisites, it can analyze those relationships and determine whether a sequence is possible.

I tested these additions using separate CSV files containing circular dependencies and missing prerequisites. In both of the situations, the program identified the problem and prevented an invalid sequence from being generated. I also expanded the input validation and introduced more flexible course selection options, making it easier to navigate the application and work with different course files.

### Course Outcomes

This enhancement primarily addresses outcomes three and four, as I originally planned. I was able to apply different data structures and algorithms to improve the application, while considering the advantages and limitations of each approach. The performance comparison was useful for outcome three, allowing me to evaluate the efficiency of the original design against the enhanced version. I also demonstrated outcome four by applying graph algorithms to solve a problem that the original application wasn’t capable of handling. The original outcome coverage plan still seems appropriate.

### Reflection

One thing that really stood out to me was that improving an application doesn’t always mean replacing what was already there. I kept the original binary search tree for displaying courses in order while introducing a hash table for more efficient searches. Retaining both structures also allowed me to compare their performance. Not necessarily something an advisor would need, but it gave me a way to measure the differences between the two approaches.

The prerequisite graph was the most challenging part of the enhancement. While representing the relationships between courses made sense, implementing cycle detection and topological sorting required more thought. I had to account for situations where prerequisites were missing, or courses depended on one another in a way that made a valid sequence impossible.

I also spent more time than I expected just working on the program’s navigation and input validation. I honestly lost count of how many times I had to go back and fix the menus. Every time I thought I had everything working correctly, testing another option seemed to reveal something else that needed adjusting. Most of these issues were relatively minor, but I wanted the application to be easy to navigate, work the way I intended, and behave consistently regardless of what the user entered.
