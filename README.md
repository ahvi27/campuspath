# CampusPath C++17 | Ubuntu
Open this folder in VS Code. Install g++ if needed with sudo apt install g++.
Use Ctrl+Shift+B or compile in the integrated terminal.

    g++ -std=c++17 -Wall -Wextra main.cpp -o campus
    ./campus

Open http://127.0.0.1:8091 and leave the terminal running. Stop with Ctrl+C.
The C++ server generates HTML and SVG locally. Inline browser scripts control the map, theme and lab slider. No external libraries or internet connection are required to run it.

Terminal only

    ./campus --text

Tests (compile separately)

    g++ -std=c++17 tests.cpp -o tests && ./tests

## Demo
Compare Main Gate to Engineering. Select either route card to change the displayed path.
Dijkstra finds 490 m via Registrar and Central Library. BFS finds 600 m via Registrar with fewer edges. Directory distances always use Dijkstra.
Search hall with linear search for three facilities. Filter Housing for two.
Try binary prefix west. Clear search to traverse the tree. Click a result or map label to change the destination.
The fictional map has 12 vertices and 18 undirected weighted walkways. Edit places and edges in campus.hpp using zero-based IDs and positive weights. Keep the graph connected.

## Code tour
main.cpp contains the terminal, local HTTP server and map presentation.
campus.hpp implements the algorithms. tests.cpp checks both route objectives against Floyd-Warshall for all pairs and checks searches, sorting and generated output.

| Structure or algorithm | Role | Time |
|---|---|---|
| Adjacency list | Build campus graph | O(V + E) |
| Linear search | Name or category substring | O(V) |
| Binary search | Lower bound and k prefix matches | O(log V + k) |
| Merge sort | Name index and alphabetical results | O(n log n) |
| Insertion sort | Nearest first | O(n²) worst case |
| Balanced binary search tree | In-order directory | O(V) |
| Linked FIFO queue | BFS discovery | O(1) per operation |
| BFS | Fewest edges | O(V + E) |
| Dijkstra | Least total distance | O(V² + E) |
| Linked stack and singly linked list | Reverse parent chain and store itinerary | O(r) |

V counts facilities, E counts edges, n counts sorted items and r counts route vertices. Search costs assume bounded names and exclude sorting and route computation.

## Algorithm lab presentation
1. Choose Main Gate to Engineering. Compare the two route cards and select BFS.
2. Open Algorithm lab. At step one Registrar and Student Cafe wait in the FIFO queue. Advance the slider to see Registrar removed and its unvisited neighbors added.
3. Inspect the stack from destination back to origin and follow the linked list forward. The diagram below shows the actual balanced name tree. The green node is your destination.
4. Close the lab, choose Dijkstra and reopen it. Finalized distances never decrease. The slider shows all vertices, including those visited after the destination.
5. Search for hall with Linear and compare it with Binary. Select Nearest to use insertion sort. Look at Current directory in the lab to explain the costs.

The BFS teaching view copies queue snapshots, adding up to O(V²) time and space. The ordinary BFS implementation runs in O(V + E) without snapshots. Walking times are estimates rounded up from 80 meters per minute. The diagram is schematic. design.hpp holds interface styles.
