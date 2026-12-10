# Blood Donation Center – CS212 Data Structures Project

A menu-driven C++ console application for managing a blood donation center:
registering donors, managing the screening line, recording donations, and keeping a history of recent updates.

## Data Structures Used

| Structure | Role in the system | Files |
|---|---|---|
| Stack (array-based) | Recent donation updates history (LIFO) | `Stack.h`, `Stack.cpp` |
| Queue (array-based) | Donors waiting for screening (FIFO) | `Queue.h`, `Queue.cpp` |
| Singly Linked List | Donor profile records | `LinkedList.h`, `LinkedList.cpp` |
| Binary Search Tree | Fast donor lookup by unique ID | `BST.h`, `BST.cpp` |
| Sorting / Searching | Exchange sort of donors by ID, linear search in the list, BST search by ID | `LinkedList.cpp`, `BST.cpp` |

All data structures are implemented manually (no `std::stack`, `std::queue`, `std::list`, or `std::map`).

## Project Structure

```
Source_Code/
├── BloodDonationCenter_Modular.vcxproj
├── include/   Donor.h, Stack.h, Queue.h, LinkedList.h, BST.h, Input.h, Operations.h
└── src/       main.cpp, Stack.cpp, Queue.cpp, LinkedList.cpp, BST.cpp, Input.cpp, Operations.cpp
Report/        Project documentation (PDF / DOCX)
Screenshots/   Execution screenshots
Tests/         Test cases
```

## Setup and How to Run

### Option 1 – Visual Studio (Windows)
1. Download the repository: **Code → Download ZIP**, then extract it.
2. Open `Source_Code/BloodDonationCenter_Modular.vcxproj` in Visual Studio 2022 or later.
3. Press **Ctrl + F5** to build and run.

### Option 2 – g++ (any OS)
```bash
cd Source_Code
g++ -std=c++17 src/*.cpp -o BloodDonationCenter
./BloodDonationCenter
```

## How to Use

Main menu:
```
1. Recent donation updates (Stack)
2. Screening queue (Queue)
3. Donor profiles (Linked List)
4. Donor lookup by ID (BST)
5. Exit
```

Typical workflow:
1. **Register a donor** – Menu 3 → Insert donor (saved in the Linked List and the BST).
2. **Add the donor to the screening line** – Menu 2 → Add donor to screening line.
3. **Screen the donor** – Menu 2 → Call next donor → choose Passed or Failed (result saved in the Stack).
4. **Record a donation** – Menu 1 → Record blood donation (only for donors who passed screening).
5. **Look up donors** – Menu 4 → Search by ID, or show Inorder / Preorder / Postorder traversal.

## Input Validation
- Non-numeric input is rejected and the user is asked again.
- Donor IDs must be positive and unique.
- Donor name cannot be empty; blood type must be one of: A+, A-, B+, B-, AB+, AB-, O+, O-.
- Empty and full states of the Stack and Queue (capacity 100) are handled with clear messages.
- A donor waiting in the screening line cannot be deleted or edited.

## Team Members

| Name | University ID | Responsibility |
|---|---|---|
| salma hesham mohamed | 200065902 | Stack |
| youssef muhammed numan | 200067870 | Queue |
| mahmoud mohamed abdelazim | 200079687 | Linked List |
| mohamed essmat khalifa | 200067775 | Binary Search Tree |
| yousef mohamed abdel elmunim | 200072066 | Input Validation & Algorithms |
| mallk ahmed ebrahim | 200081746 | Main Menu & Integration and Report|