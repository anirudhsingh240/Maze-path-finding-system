🧩 Maze Path Finding System

📌 Project Overview

The Maze Path Finding System is a Data Structures and Algorithms (DSA) based project developed using the C programming language.

The main objective of this project is to find a path between a starting point and a destination inside a maze using two graph traversal algorithms: Breadth First Search (BFS) and Depth First Search (DFS).

The project represents the maze as a graph and uses a queue, arrays, and linked lists to implement pathfinding operations.

✨ Features

- User-defined maze creation.
- Supports both BFS and DFS algorithms.
- Finds the shortest path using BFS.
- Explores possible paths using DFS.
- Uses an adjacency list to represent the graph.
- Displays the path with row and column coordinates.
- Calculates the total number of steps.
- Detects when no valid path exists.
- Menu-driven interface.

🛠️ Technologies Used

- Programming Language: C
- Data Structures: Graph, Queue, Array, Linked List
- Algorithms: BFS and DFS
- Memory Management: Dynamic Memory Allocation

📚 DSA Concepts Implemented

Concept| Purpose
Graph| Represents the maze
Adjacency List| Stores connections between cells
BFS| Finds the shortest path
DFS| Explores possible paths
Queue| Manages vertices during BFS
Array| Stores maze and visited information
Linked List| Stores graph connections

🎮 Maze Representation

The maze uses the following values:

- "0" = Open path
- "1" = Wall / Blocked path

Example:

0 0 1 0 0
1 0 1 0 1
0 0 0 0 0
1 1 1 0 1
0 0 0 0 0

The user enters the starting and ending coordinates to find a path.

⚙️ How It Works

1. The user enters the number of rows and columns.
2. The user creates a maze using 0 and 1.
3. The program converts the maze into a graph.
4. The user enters the starting and ending positions.
5. The user selects BFS, DFS, or both.
6. The program searches for a valid path.
7. The path and total steps are displayed.

🚀 How to Run the Project

Step 1: Clone the Repository

git clone YOUR_REPOSITORY_URL

Step 2: Open the Project Folder

cd Maze-Path-Finding-System

Step 3: Compile the Code

gcc main.c -o maze

Step 4: Run the Program

./maze

📊 Algorithm Complexity

Let:

- V = Number of walkable cells (vertices).
- E = Number of connections (edges).

Algorithm| Time Complexity
Graph Creation| O(V + E)
BFS| O(V + E)
DFS| O(V + E)

🎯 Learning Outcomes

- Understanding graph representation.
- Learning BFS and DFS traversal.
- Understanding queue implementation.
- Working with linked lists.
- Applying DSA concepts to a real-world problem.
- Improving problem-solving and logical thinking.

🔮 Future Improvements

- Display the maze with a graphical interface.
- Highlight the shortest path inside the maze.
- Support larger and randomly generated mazes.
- Add diagonal movement.
- Allow multiple starting and ending points.

👨‍💻 Author

Anirudh Singh

Roll Number: 25EACCS039

📄 License

This project is developed for educational and academic purposes.
