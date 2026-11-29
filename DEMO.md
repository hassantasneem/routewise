# Live demonstration guide

Run from the project root and start with an empty system. Enter each value followed by Enter. Use option 22 once to load sample data.

| Demo | Values in sequence | Expected result |
|---|---|---|
| Load sample | 22, 17 | 3 customers, 7 parcels, 8 locations; 7 registered |
| Track | 3, 1001 | Warehouse to Airport, Registered |
| Queue two normal | 4, 1001, 4, 1002 | Both Pending |
| Add four urgent | 5, 1004, 5, 1005, 5, 1006, 5, 1007 | Heap prioritizes 1005; 1007 same priority but later |
| Pending | 9 | Normal and urgent displayed separately |
| Dispatch twice | 6, 6 | 1005, then 1007 |
| Undo dispatch | 8 | 1007 Pending again, original arrival retained |
| Dispatch remaining | 6, 6, 6, 6, 6 | 1007, 1006, 1004, 1001, 1002 |
| Complete then undo | 7, 1001, 8 | 1001 Delivered then Dispatched |
| History | 19 | Chronological status operations, latest undone event removed |
| Tree comparison | 16, 1007 | Heights 7 and 3, comparisons 7 and 3 |
| Graph display | 11 | Both adjacency representations |
| BFS | 12, 0, 4 | Traversal and reachable |
| DFS | 13, 0, 4 | Traversal and reachable |
| Dijkstra | 14, 0, 4 | Warehouse -> City Center -> Railway Station -> Airport, 14 km |
| Prim | 15 | 7 roads, 33 km |
| Exit | 18 | Clean exit |

For registration on a fresh run: 22; 1, 104, Demo Customer, 03000000004, Demo Address; 2, 1008, 104, 0, 4, 2.4, 4; 3, 1008. Registering new IDs changes tree height and the sample comparison, so use a fresh run for the exact 7-vs-3 result.

For disconnected-network checks: start a fresh run, enter 22, then 20, Isolated Depot. Option 14, 0, 8 finds no route; option 15 reports no spanning tree. Option 21, 0, 8, 2 connects the depot; shortest route to it becomes 2 km. See `tests/disconnected_dispatch_input.txt` for verifying that dispatch is blocked until a route exists.

Sample location indexes: 0 Warehouse, 1 City Center, 2 University, 3 Hospital, 4 Airport, 5 Railway Station, 6 Industrial Area, 7 Residential Area.

Take real screenshots of your own run for registration, urgent dispatch, tracking, and shortest route; also consider BST/AVL, BFS/DFS, undo and MST. Existing captures are from the Linux test environment.
