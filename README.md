# Browser Back/Forward Navigation Simulator Using Two Stacks

A Data Structures & Algorithms (DSA) mini project written in **C (C11)** that simulates web browser **Back** and **Forward** history navigation using two Last-In, First-Out (**LIFO**) stacks, accompanied by an interactive web-based visualizer.

🔗 **Live Interactive Simulator:** https://rohan-bar.github.io/Browser-back-forward/

---

## Student & Project Details

* **Name:** Rohan Bar
* **University Roll Number:** 27600125076
* **Department:** Computer Science & Engineering (B.Tech — 3rd Semester, Section B)
* **Institution:** Budge Budge Institute of Technology (BBIT)
* **Subject:** Data Structures & Algorithms (Mini Project)
* **Academic Session:** 2026–2027

---

## Features

* **Two-Stack Navigation Engine:** Uses a `Back Stack` and a `Forward Stack` (fixed capacity `MAX_SIZE = 5`, `URL_LEN = 100`) alongside an active `currentPage` buffer initialized to `"Home"`.
* **Visit New Page:** Pushes the current page onto the `Back Stack`, updates `currentPage` to the new URL, and clears the `Forward Stack`.
* **Navigate Back:** Pushes the current page onto the `Forward Stack` and pops the most recent page from the `Back Stack`.
* **Navigate Forward:** Pushes the current page onto the `Back Stack` and pops the top page from the `Forward Stack`.
* **Display Status:** Displays the active current page and the contents (`top` index) of both stacks.
* **Safe Input & Boundary Handling:** Prevents stack underflow, handles capacity limits cleanly, and validates menu choices and URL strings.
* **Interactive Web Interface:** Includes `index.html` hosted via GitHub Pages to visualize stack transitions in real time.

---

## How It Works

| Operation | Action on `currentPage` | Action on `Back Stack` | Action on `Forward Stack` | Time Complexity |
| :--- | :--- | :--- | :--- | :---: |
| **Visit (`url`)** | Updated to `url` | Push previous `currentPage` | Cleared (`top = -1`) | O(1) |
| **Back** | Replaced by popped page | Pop top page | Push previous `currentPage` | O(1) |
| **Forward** | Replaced by popped page | Push previous `currentPage` | Pop top page | O(1) |
| **Display Status** | Displayed | Printed bottom-to-top | Printed bottom-to-top | O(N) |

---

## Repository Structure

* `main.c` — C source code implementing the two-stack simulator
* `index.html` — Interactive browser simulator web interface
* `Browser_Back_Forward_Project_Report.docx` — Complete project report & documentation
* `README.md` — Project overview and usage instructions

---

## How to Compile and Run (C Program)

1. **Clone the repository:**
   git clone https://github.com/Rohan-Bar/Browser-back-forward.git
   cd Browser-back-forward

2. **Compile using GCC:**
   gcc -Wall -Wextra -std=c11 main.c -o main

3. **Run the executable:**
   * Linux / macOS: `./main`
   * Windows: `.\main.exe`

---

## Sample Output

=== Browser Back/Forward Simulator ===
Initial Current Page: Home

1. Visit New Page
2. Back
3. Forward
4. Display Status
5. Exit
Enter your choice: 1
Enter page URL/name: google.com
Visited: google.com

Enter your choice: 1
Enter page URL/name: github.com
Visited: github.com

Enter your choice: 2
Moved Back -> Current Page: google.com

Enter your choice: 4

--- Browser Navigation Status ---
Current Page : google.com
Back Stack   : Home (top = 0)
Forward Stack: github.com (top = 0)
---------------------------------
