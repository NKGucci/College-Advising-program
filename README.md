# CS 300: Data Structures and Algorithms — Portfolio Submission

## Artifacts Included
- **Project One (`CS300_Project_One_Noah_Kersey.docx` / `.pdf`)**: Runtime and memory analysis comparing a vector, hash table, and binary search tree (BST) for the ABC University (ABCU) course-advising software, along with the final data structure recommendation.
- **Project Two (`ProjectTwo.cpp`)**: Self-contained C++ command-line application that loads and validates the ABCU course catalog CSV into a binary search tree, prints all Computer Science and Math courses in alphanumeric order via in-order traversal, and looks up individual course titles and prerequisites.

---

## Course Reflection

### What was the problem you were solving in the projects for this course?
The goal across Project One and Project Two was to design and build an advising assistance program for Computer Science advisors at ABC University (ABCU). Advisors needed a reliable way to load a CSV file of course data, view a sorted alphanumeric list of every course in the program, and quickly search for a specific course to see its title and prerequisites. Project One focused on analyzing the best data structure for those operations, and Project Two turned that analysis into a working, single-file C++ application.

### How did you approach the problem? Consider why data structures are important to understand.
I started in Project One by writing pseudocode and comparing the runtime and memory tradeoffs of three data structures—a vector, a hash table with chaining, and a binary search tree—across loading, searching, and printing a sorted course list. Understanding data structures was critical because each option optimizes for a different workload: a hash table provides fast average-case lookups (`O(1)`) but does not keep courses sorted; a vector is compact and easy to iterate through but requires a separate sort (`O(n log n)`) to print in order; and a binary search tree naturally maintains sorted order so an in-order traversal prints the entire catalog alphanumerically in `O(n)` time while still supporting `O(log n)` average-case lookups. Because advisors regularly need both sorted listings and individual course lookups, I recommended and implemented a binary search tree in Project Two.

### How did you overcome any roadblocks you encountered while going through the activities or project?
The biggest technical roadblock in Project Two was validating prerequisites during CSV loading, since a course listed near the top of the file can reference a prerequisite that appears on a later line. I solved this by using a two-pass loader that first parses every line, checks formatting, and collects all valid course numbers, and then validates every prerequisite reference in a second pass before inserting into the tree. I also handled common runtime edge cases—such as users entering lowercase course IDs or selecting print/search before loading a file—by normalizing search input to uppercase and guarding menu options until data is loaded. Finally, because a BST manages nodes dynamically on the heap, I implemented a proper recursive destructor and verified the compiled binary with sanitizers and Valgrind to confirm zero memory leaks and zero compiler warnings.

### How has your work on this project expanded your approach to designing software and developing programs?
Working through Project One before writing code in Project Two reinforced the value of analyzing requirements and Big-O tradeoffs up front. Instead of jumping straight into implementation and refactoring later, mapping out the data structure, validation logic, and edge cases in pseudocode first made the C++ build faster, cleaner, and far less error-prone. It also trained me to think about how a program's performance scales as datasets grow—for example, recognizing when a standard BST could degrade toward `O(n)` on pre-sorted input and when a self-balancing tree would be warranted.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
Building `ProjectTwo.cpp` as a single standalone file without external parser libraries pushed me to keep the code strictly modular and readable. I separated CSV parsing, validation, the `BinarySearchTree` class, and the interactive menu into focused, single-purpose functions with descriptive names, clear error messages, and concise comments. That separation makes the program easy for another developer to follow and adapt—if the catalog format changes or if the BST ever needs to be swapped for an AVL or red-black tree, only the relevant module has to change without rewriting the rest of the application.
