STUDENT MANAGEMENT SYSTEM - CS120 PROJECT PACKAGE

CONTENTS
--------
main.cpp     C++ console application: core student-management logic.
index.html   Browser dashboard layout.
style.css    Dark-blue dashboard styling.
script.js    Frontend preview interactions (add/search/display and grade summary).

HOW TO OPEN THE FRONTEND PREVIEW
--------------------------------
1. Keep index.html, style.css and script.js in the same folder.
2. Double-click index.html to open it in a web browser.

HOW TO COMPILE AND RUN THE C++ PROGRAM
--------------------------------------
Using g++:
    g++ main.cpp -o student_management

Windows:
    student_management.exe

Linux/macOS:
    ./student_management

IMPORTANT INTEGRATION NOTE
--------------------------
The HTML/CSS/JavaScript files currently provide a browser-based interface preview.
They are NOT connected to main.cpp yet. The browser preview uses JavaScript for its
demonstration interactions, while main.cpp independently contains the C++ console
project logic. For the final CS120 submission, C++ must perform the real core work.
A C++ backend/API or CGI integration must be implemented and tested before claiming
that the website is powered by C++.

The C++ starter stores records in memory only; records are lost when the program exits.
Add persistent file storage if required by your instructor.

ACADEMIC NOTE
-------------
Understand and test the code with your group. Declare significant AI assistance in
your report, as required by the CS120 project guidelines.
