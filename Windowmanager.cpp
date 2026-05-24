#include <iostream>
#include <string>
using namespace std;

struct WindowNode {
    string title;
    string color;
    int    width;
    int    height;

    WindowNode* prev;
    WindowNode* next;

    WindowNode(string t, string c, int w, int h) {
        title  = t;
        color  = c;
        width  = w;
        height = h;
        prev   = NULL;
        next   = NULL;
    }
};

class WindowManager {
private:
    WindowNode* head;
    int         count;


    bool windowExists(string title) {
        WindowNode* cur = head;
        while (cur != NULL) {
            if (cur->title == title)
                return true;   
            cur = cur->next;
        }
        return false;  
    }

public:
    WindowManager() {
        head  = NULL;
        count = 0;
    }

    ~WindowManager() {
        WindowNode* cur = head;
        while (cur != NULL) {
            WindowNode* temp = cur->next;
            delete cur;
            cur = temp;
        }
    }
    void createWindow(string title, string color,
                      int width = 800, int height = 600) {      
        if (windowExists(title)) {
            cout << "[ERROR] Window \"" << title
                 << "\" pehle se exist karti hai! Duplicate nahi bana sakte.\n";
            return; 
        }

        WindowNode* newWin = new WindowNode(title, color, width, height);

        if (head == NULL) {
            head = newWin;
        } else {
            newWin->next  = head;
            head->prev    = newWin;
            head          = newWin;
        }

        count++;
        cout << "[CREATE] Window created: \"" << title << "\""
             << " | Color: " << color
             << " | Size: "  << width << "x" << height
             << " | Total windows: " << count << "\n";
    }

    void activateWindow(string title) {
        WindowNode* cur = head;
        while (cur != NULL && cur->title != title) cur = cur->next;

        if (cur == NULL) {
            cout << "[ACTIVATE] Window \"" << title << "\" nahi mili!\n";
            return;
        }
        if (cur == head) {
            cout << "[ACTIVATE] \"" << title << "\" already active hai.\n";
            return;
        }

        if (cur->prev != NULL)
         cur->prev->next = cur->next;
        if (cur->next != NULL) 
        cur->next->prev = cur->prev;
        cur->prev  = NULL;
        cur->next  = head;
        head->prev = cur;
        head       = cur;

        cout << "[ACTIVATE] \"" << title << "\" ab active window hai (head).\n";
    }

    void resizeWindow(string title, int newWidth, int newHeight) {
        WindowNode* cur = head;
        while (cur != NULL && cur->title != title) cur = cur->next;

        if (cur == NULL) {
            cout << "[RESIZE] Window \"" << title << "\" nahi mili!\n";
            return;
        }

        int oldW = cur->width, oldH = cur->height;
        cur->width  = newWidth;
        cur->height = newHeight;

        cout << "[RESIZE] \"" << title << "\": "
             << oldW << "x" << oldH << "  ->  "
             << newWidth << "x" << newHeight << "\n";
    }

    void deleteWindow(string title) {
        WindowNode* cur = head;
        while (cur != NULL && cur->title != title) cur = cur->next;

        if (cur == NULL) {
            cout << "[DELETE] Window \"" << title << "\" nahi mili!\n";
            return;
        }

        if (cur == head) {
            head = head->next;
            if (head != NULL) head->prev = NULL;
        } else {
            if (cur->prev != NULL) cur->prev->next = cur->next;
            if (cur->next != NULL) cur->next->prev = cur->prev;
        }

        delete cur;
        count--;

        cout << "[DELETE] \"" << title << "\" delete ho gayi."
             << " | Baqi windows: " << count << "\n";
    }

    void displayAll() {
        if (head == NULL) { cout << "[LIST] Koi window nahi hai.\n\n"; return; }

        cout << "\n--- Window List (HEAD = Active) ---\n";
        WindowNode* cur = head;
        int pos = 1;
        while (cur != NULL) {
            cout << "  " << pos++ << ". "
                 << "\"" << cur->title << "\""
                 << " | Color: " << cur->color
                 << " | Size: "  << cur->width << "x" << cur->height;
            if (cur == head) cout << "  <- ACTIVE";
            cout << "\n";
            cur = cur->next;
        }
        cout << "-----------------------------------\n\n";
    }
};

int main() {
    cout << "========================================\n";
    cout << "  Window Manager ADT\n";
    cout << "========================================\n\n";

    WindowManager wm;


    cout << "=== Creating Windows ===\n";
    wm.createWindow("Terminal", "Black");
    wm.createWindow("Browser",  "Blue");
    wm.createWindow("Editor",   "Green");
    wm.createWindow("Music",    "Purple");
    wm.displayAll();

    cout << "=== Duplicate Create Test ===\n";
    wm.createWindow("Browser",  "Red");   
    wm.createWindow("Terminal", "White");  
    wm.createWindow("Settings", "Gray");   
    wm.displayAll();

    cout << "=== Activating Windows ===\n";
    wm.activateWindow("Terminal");
    wm.displayAll();

    cout << "=== Resizing Windows ===\n";
    wm.resizeWindow("Browser", 1280, 720);
    wm.displayAll();

    cout << "=== Deleting Windows ===\n";
    wm.deleteWindow("Terminal");
    wm.displayAll();

    cout << "=== Create after Delete ===\n";
    wm.createWindow("Terminal", "Black");  
    wm.displayAll();

    return 0;
}