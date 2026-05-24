# Window Manager ADT

A lightweight, console-based simulation of a desktop window manager written in C++. This project demonstrates the practical application of data structures by using a **Doubly Linked List** to manage and manipulate application windows in real-time.

## Features

- **Create Windows:** Dynamically spawn new windows with a unique title, background color, and specific dimensions (defaulting to 800x600).
- **Duplicate Prevention:** Prevents the creation of multiple windows sharing the same title.
- **Activate Window:** Simulates focusing or bringing a window to the foreground by moving its node to the **Head** of the doubly linked list.
- **Dynamic Resizing:** Modify the width and height of an existing window on the fly.
- **Close/Delete Windows:** Efficiently safely remove a window node from any position in the list and free memory.
- **State Display:** Visualize the current stack of windows, explicitly highlighting which window is currently active.

## Data Structure Architecture

The system utilizes a custom Doubly Linked List where each node represents an independent window:

```text
[Head / Active] <--> [Window Node] <--> [Window Node] <--> NULL

Compilation
Open your terminal and run the following command:

Bash
g++ Windowmanager.cpp -o WindowManager
Running the Application
Execute the compiled binary:

Bash
./WindowManager
Sample Output Simulation
The program includes a built-in test suite in main() that demonstrates:

Creating sequential windows (Terminal, Browser, Editor, Music).

Handling blocked duplicate creation attempts.

Activating a window and shifting it to the active position.

Resizing properties and deleting nodes safely.
