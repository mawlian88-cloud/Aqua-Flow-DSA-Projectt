# Aqua Flow — Water Company Management System

A C++17 console application for a small water supply company. It demonstrates:
- Singly linked list as the primary customer-record store
- Hash table with separate chaining for average O(1) ID lookup
- AVL tree for balanced ID indexing and ascending-order display
- FIFO queue for service complaints
- Stack for undoing the latest customer add/update/delete
- Merge Sort for reports by ID, name, units, or bill
- Text-file persistence in `water_customers.txt`

## Billing rule
`Bill = (Units × Rs. 45) + Rs. 150`

## Build and run
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Aqua_Flow.cpp -o Aqua_Flow
./Aqua_Flow
```
On Windows (MinGW):
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Aqua_Flow.cpp -o Aqua_Flow.exe
Aqua_Flow.exe
```

The program creates/uses `water_customers.txt` in its working directory. It stores one customer per three lines: ID, name, units. The bill is recalculated on load so that stored bills cannot become inconsistent with the current fixed tariff.

## Main menu
1. Add customer
2. Display all customers
3. Search by customer ID
4. Display customers in ID order (AVL)
5. Update water units
6. Delete customer
7. Add complaint
8. Process next complaint
9. Undo last customer change
10. Sorted report
11. Revenue summary
12. Save records
13. View pending complaints
0. Save and exit

## Notes
- Customer IDs are unique and treated as fixed keys.
- Water units must be non-negative; names and complaint descriptions must not be empty.
- Undo covers customer add, update, and delete. Complaint queue operations are not undoable.
- Complaints are held in memory during the current run; customer records persist in the text file.
- Upload `Aqua_Flow.cpp`, this README, and the project report to a GitHub repository, then replace the repository placeholder in the report with your actual URL.
