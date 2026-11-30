# Browser Back/Forward Navigation Simulator Using Two Stacks

A Data Structures & Algorithms (DSA) mini project implemented in **C (C11)** that simulates web browser **Back** and **Forward** history navigation using two Last-In, First-Out (**LIFO**) stacks, paired with an interactive browser-based visualizer.

## Quick Links

* **Live Interactive Website:** https://rohan-bar.github.io/Browser-back-forward/
* **GitHub Repository:** https://github.com/Rohan-Bar/Browser-back-forward
* **Project Report (Word Document):** https://1drv.ms/w/c/042347949218276c/IQB36e0rF6HySbGiTG_rvtuLAU01KXHFUZebsFh_d5_sDoE?e=gbz3HX

---

## Student & Project Information

* **Name:** Rohan Bar
* **University Roll Number:** 27600125076
* **Degree & Department:** B.Tech in Computer Science & Engineering (3rd Semester, Section B)
* **Institution:** Budge Budge Institute of Technology (BBIT)
* **Faculty Guide:** Prof. Nivedita Das
* **Subject:** Data Structures & Algorithms (Individual Mini Project)
* **Academic Session:** 2026–2027
* **Submission Date:** 30 November 2026

---

## Project Overview

Modern web browsers rely on two independent **LIFO stacks** to track page navigation history in O(1) time:
1. **Back Stack (`backStack`):** Stores previously visited pages before the current page.
2. **Forward Stack (`forwardStack`):** Stores pages stepped back from using the **Back** action, and is immediately cleared whenever a new page is visited.
3. **Current Page (`currentPage`):** Stores the currently active page (initialized to `"Home"` in the C CLI simulator and `home.edu` in the web visualizer).

---

## Key Features

* **Two-Stack CLI Simulator (`main.c`):**
  * Fixed-capacity array-based stacks (`MAX_SIZE = 5`, `URL_LEN = 100`) implemented in standard C11.
  * Supports **Visit New Page**, **Back**, **Forward**, **Display Status** (with `top` pointers), and **Exit**.
  * Handles empty-stack underflows (`No previous page available.` / `No forward page available.`), full-stack capacity shifting, and safe input buffer reading (`readLine`).
* **Interactive Web Visualizer (`index.html`):**
  * Hosted live on GitHub Pages at https://rohan-bar.github.io/Browser-back-forward/.
  * Provides quick-visit presets (`google.com`, `github.com`, `stackoverflow.com`, `wikipedia.org`, `geeksforgeeks.org`), custom URL entry, **Back**, **Forward**, and **Reset** controls, and real-time `top` index inspection for both stacks.

---

## Operations & Complexity Analysis

| Operation | Action on `currentPage` | Action on `Back Stack` | Action on `Forward Stack` | Time Complexity |
| :--- | :--- | :--- | :--- | :---: |
| **Visit (`url`)** | Updated to `url` | Push previous `currentPage` | Cleared (`top = -1`) | O(1) |
| **Back** | Replaced by popped page | Pop top page | Push previous `currentPage` | O(1) |
| **Forward** | Replaced by popped page | Push previous `currentPage` | Pop top page | O(1) |
| **Display Status** | Displayed | Printed bottom-to-top | Printed bottom-to-top | O(N) |

* **Auxiliary Space Complexity:** O(N) where N = MAX_SIZE (5 entries of 100 characters per stack).

---

## Repository Structure

* `main.c` — C11 source code for the two-stack CLI simulator
* `index.html` — Interactive web-based two-stack visualizer
* `Browser_Back_Forward_Project_Report.docx` — Complete BBIT mini project report & diagrams
* `README.md` — Project documentation and setup guide

---

## How to Compile and Run (`main.c`)

1. **Clone the repository:**
   git clone https://github.com/Rohan-Bar/Browser-back-forward.git
   cd Browser-back-forward

2. **Compile using GCC:**
   gcc -Wall -Wextra -std=c11 main.c -o main

3. **Run the program:**
   * **Linux / macOS:** `./main`
   * **Windows (PowerShell / Command Prompt):** `.\main.exe`

---

## Sample CLI Execution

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

1. Visit New Page
2. Back
3. Forward
4. Display Status
5. Exit
Enter your choice: 1
Enter page URL/name: youtube.com
Visited: youtube.com

1. Visit New Page
2. Back
3. Forward
4. Display Status
5. Exit
Enter your choice: 2
Moved Back -> Current Page: google.com

1. Visit New Page
2. Back
3. Forward
4. Display Status
5. Exit
Enter your choice: 4

--- Browser Navigation Status ---
Current Page : google.com
Back Stack   : Home (top = 0)
Forward Stack: youtube.com (top = 0)
---------------------------------

---

## Verified Test Cases

| Test ID | Scenario | Expected Result | Status |
| :--- | :--- | :--- | :---: |
| **TC-01** | Press **Back** when `Back Stack` is empty | Displays `No previous page available.` | Pass |
| **TC-02** | Press **Forward** when `Forward Stack` is empty | Displays `No forward page available.` | Pass |
| **TC-03** | Visit `google.com`, then visit `github.com` | `currentPage` becomes `github.com`; `google.com` pushed to `Back Stack` | Pass |
| **TC-04** | Press **Back** after visiting two pages | Returns to `google.com`; `github.com` pushed to `Forward Stack` | Pass |
| **TC-05** | Press **Forward** after pressing **Back** | Returns to `github.com` | Pass |
| **TC-06** | Press **Back**, then visit `wikipedia.org` | Opens `wikipedia.org` and clears `Forward Stack` | Pass |
| **TC-07** | Select **Display Status** | Prints `currentPage`, `Back Stack`, and `Forward Stack` with `top` indices | Pass |
| **TC-08** | Select **Exit** | Prints exit confirmation and terminates cleanly | Pass |
