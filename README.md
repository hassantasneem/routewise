# RouteWise — Smart Delivery and Route Optimization System

CL2001 Data Structures Lab | Console C++ application | Three-member team

RouteWise models a courier company: register customers and parcels, track parcels, schedule normal and urgent deliveries, undo status changes, and find efficient routes in a weighted city network.

---

## Team
* **Muhammad Hassan Tasneem** - [GitHub Profile](https://github.com/hassantasneem)
* **Mahad Itqaan Naser** - [GitHub Profile](https://github.com/mahaddnasir)
* **Abdul Muqeet** - [GitHub Profile](https://github.com/Abdul-muqeet602)

---


## Build and run (VS Code / Windows)

1. Install a GCC/MinGW C++ compiler if `g++ --version` does not work.
2. Open the **RouteWise_v2** folder in VS Code (the folder containing `src`, `data` and this README).
3. Open the terminal with Ctrl+J. Compile from the project root:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o routewise.exe
.\routewise.exe
```

Alternatively, Ctrl+Shift+B runs the supplied VS Code build task. On Linux/macOS use `g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o routewise` followed by `./routewise`.

Choose **22** to load the example dataset into an empty system. Choose **17** to check that there are 3 customers, 7 parcels and 8 locations. This version starts empty and does not use command-line arguments. To use custom data, add locations and roads, then customers and parcels. All data changes are in memory; restarting clears them. File persistence is not required by the specification.

## Menu reference

| Option | Operation | Structure / algorithm |
|---:|---|---|
| 1 | Register customer | Dynamic array, pointers |
| 2 | Register parcel | Dynamic array, hash table, BST, AVL |
| 3 | Track parcel | Linear-probing hash table |
| 4 | Add normal request | Linked queue (FIFO) |
| 5 | Add urgent request | Array max heap |
| 6 | Process next delivery | Heap or queue, Dijkstra route, undo/history |
| 7 | Mark delivered | Status change, stack, history |
| 8 | Undo last status operation | Linked stack, queue/heap restoration, history tail removal |
| 9 | Pending deliveries | Queue and heap display |
| 10 | Display parcel records | BST inorder |
| 11 | Display city network | Adjacency list and matrix |
| 12 | BFS traversal | Custom array queue |
| 13 | DFS traversal | Custom array stack |
| 14 | Shortest route | Dijkstra |
| 15 | Minimum delivery network | Prim |
| 16 | Compare BST / AVL | Tree heights and visited-node counts |
| 17 | Statistics | Record counts |
| 18 | Exit | Destructors |
| 19 | Delivery history | Doubly linked list |
| 20 | Add location | Graph vertex |
| 21 | Add/update road | Graph edge, both representations |
| 22 | Load sample dataset | Basic text file reading |

## Architecture and ownership

- `src/common/Models.h`: shared Customer, Parcel, status definitions and display function.
- `src/records/`: RecordArray (owns dynamic Customer/Parcel objects), HashTable, BST, AVL, RecordManager.
- `src/delivery/`: Request, Queue, MaxHeap, UndoStack, History, DeliveryManager.
- `src/network/`: Graph, VertexQueue, Traversal, Dijkstra, Prim.
- `src/common/Input.h`, `SampleData.h` and `src/main.cpp`: user input, sample loading and integration.
- `tests/`: separate module tests and interactive application test inputs/recorded outputs.
- `screenshots/`: actual Linux xterm captures of this version running with redirected test inputs. They are not Windows/VS Code screenshots; capture your own demonstration screenshots before submission.

Records are allocated once. Hash and trees, delivery requests and undo records borrow the same Parcel pointer. History stores status snapshots. Only RecordArray deletes customers and parcels; other structures delete their own nodes or arrays. Objects owning memory must not be copied or assigned; this program passes them by reference and does not copy them.

The graph uses sorted singly linked adjacency lists and an array-backed matrix (index `row * capacity + column`). Both are updated on every road addition/update. Roads are undirected and strictly positive. The graph expands as needed. The sample network is illustrative, not a real geographic map.

A normal parcel enters a FIFO queue; urgent parcels enter a max heap. Equal urgent priority uses arrival sequence. Urgent work is selected first. The menu checks the shortest route before removing a request; an unreachable head request stays pending until a road makes it reachable or the scheduling operation is undone when it is the most recent status change. Lower-priority requests do not bypass it. Status lifecycle: Registered -> Pending -> Dispatched -> Delivered. Undo reverses scheduling, dispatch or delivery (not registration or graph editing), restores the exact queue/heap order and removes the latest history entry.

## Complexity

Let n be parcels, c customers, q normal pending requests, h urgent pending requests, V vertices, E undirected roads, H tree height and k history entries. Space below is auxiliary unless specified.

| Operation | Time | Notes / space |
|---|---|---|
| Customer lookup / registration | O(c) | Dynamic records, O(c+n) allocated storage overall |
| Append record | O(1) amortized, O(c+n) growth | Array grows by doubling |
| Hash lookup | O(1) expected, O(n) worst | O(n) table storage; expected depends on hash distribution |
| Hash insert | O(1) expected amortized; O(n^2) worst resize with heavy collisions | Linear probing, rehash on growth |
| BST insertion/search | O(H), O(n) worst | O(n) nodes; recursive insert uses O(H) stack |
| BST height/inorder | O(n) | O(H) recursive stack |
| AVL insert/search | O(log n) worst | O(n) nodes; O(log n) recursive insert stack |
| AVL height / inorder | O(1) / O(n) | Height stored; traversal O(log n) stack |
| Register parcel (integrated) | O(c+n) worst tree-shape cost, excluding pathological rehash | Worst O(c+n^2) if rehash has heavy collisions |
| Queue enqueue/dequeue/peek | O(1) | O(q) nodes |
| Heap push/pop | O(log h) normally; growth push O(h) | O(h) storage |
| Undo stack push/pop; history append/remove | O(1) | O(k) nodes |
| Undo scheduling | O(q) normal or O(h) urgent | Remove request by pointer |
| Undo dispatch | O(1) normal, O(log h) urgent excluding growth | Restore front or heap |
| Display history | O(k) | O(1) auxiliary |
| Graph storage | — | O(V^2+E) (matrix plus adjacency lists) |
| Add location | O(V) normally, O(V^2) on growth | Duplicate name check and capacity expansion |
| Add/update road | O(deg(a)+deg(b)) | Sorted adjacency lists; matrix writes O(1) |
| Graph display | O(V^2+E) | Both representations |
| BFS / DFS | O(V+E) | O(V) visited and queue/stack |
| Dijkstra | O(V^2+E) | O(V) arrays; no STL priority queue |
| Prim | O(V^2) | O(V) arrays, matrix scans |
| System statistics | O(n) | Four counters |

## Demonstration

See `DEMO.md` for exact inputs. Expected original sample results: urgent dispatch 1005 before 1007 (equal priority), normal 1001 before 1002; BST height 7 vs AVL height 3; Warehouse -> City Center -> Railway Station -> Airport, 14 km; MST 33 km (7 selected roads).

The sample is in `data/sample.txt`: location count and names (one per line); road count and rows `source destination distance`; customer count and four lines per customer (`id`, `name`, `phone`, `address`); parcel count and rows `trackingId customerId sourceIndex destinationIndex weight priority`. Indices are zero-based. Loading is intentionally only for an empty system; a malformed file can leave partial data, so restart and correct the file before retrying. The included file has been tested.

## Independent module tests

From the repository root:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic tests/records_test.cpp -o records_test.exe
.\records_test.exe
g++ -std=c++11 -Wall -Wextra -pedantic tests/delivery_test.cpp -o delivery_test.exe
.\delivery_test.exe
g++ -std=c++11 -Wall -Wextra -pedantic tests/network_test.cpp -o network_test.exe
.\network_test.exe
```

For application test inputs on Windows PowerShell, use `Get-Content tests/demo_input.txt | .\routewise.exe` (or Command Prompt `routewise.exe < tests/demo_input.txt`). On Linux `./routewise < tests/demo_input.txt`. Tests use standard `assert` from `<cassert>`; it is only a test utility and is not a data structure. `tests/verification.txt` records the checks actually performed.

## Scope and decisions

The eight specification modules and 18 sample menu actions are covered, with options 19–22 exposing history, location/road editing and sample data. Custom structures replace all assessment STL containers. No custom templates, lambdas, exceptions, `auto`, stringstream, pointer-to-pointer, overloaded operators, command-line arguments, GUI, login, database, persistent storage or advanced reporting. Basic C++ features such as `struct`, `class`, `enum`, references, recursive tree functions, `new/delete`, `string`, `fstream`, `iomanip`, header guards and `long long` remain. Graph matrix allocation uses a flat dynamic array rather than double pointers. The specification lists singly/doubly/circular linked lists in course alignment but does not explicitly require each variant in the modules; singly and doubly linked lists are implemented, no separate circular list or driver subsystem. Confirm with the instructor if all three variants are expected.

See `TEAM_WORKFLOW.md` for branch ownership and honest contribution workflow. No remote repository has been created or published by this package.
