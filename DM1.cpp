#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <windows.h>
using namespace std;

// Color functions
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void clearScreen() {
    system("cls");
}

void printWelcome() {
    setColor(11);
    cout << "=============================================================\n";
    cout << "           UET CAMPUS PATH FINDER SYSTEM                   \n";
    cout << "           Graph Algorithms Implementation                 \n";
    cout << "=============================================================\n";
    setColor(7);
}

void printMainMenu() {
    setColor(10);
    cout << "\n================== MAIN MENU ==================\n";
    cout << "  1. View Campus Locations                    \n";
    cout << "  2. BFS Traversal                            \n";
    cout << "  3. DFS Traversal                            \n";
    cout << "  4. Find Shortest Path                       \n";
    cout << "  5. Show Campus Map                          \n";
    cout << "  6. Show Connections                         \n";
    cout << "  7. Find Multiple Paths                      \n";
    cout << "  8. Graph Analysis                           \n";
    cout << "  9. About Project                            \n";
    cout << "  0. Exit                                     \n";
    cout << "==============================================\n";
    setColor(14);
    cout << "  Select option (0-9): ";
    setColor(7);
}

class Graph {
private:
    int matrix[15][15];
    string places[15];
    
public:
    Graph() {
        // Initialize all to 0
        for(int i=0; i<15; i++) {
            for(int j=0; j<15; j++) {
                matrix[i][j] = 0;
            }
        }
        
        // Set place names
        places[0] = "Main Gate";
        places[1] = "Admin Block";
        places[2] = "Civil Eng";
        places[3] = "Electrical Eng";
        places[4] = "Computer Science";
        places[5] = "Library";
        places[6] = "Student Center";
        places[7] = "Cafeteria";
        places[8] = "Auditorium";
        places[9] = "Hostel Area";
        places[10] = "Sports Complex";
        places[11] = "Masjid";
        places[12] = "Research Center";
        places[13] = "Parking";
        places[14] = "Medical Center";
        
        // Add connections
        addEdge(0, 1, 100);
        addEdge(0, 13, 50);
        addEdge(1, 2, 150);
        addEdge(1, 3, 120);
        addEdge(2, 4, 200);
        addEdge(3, 4, 180);
        addEdge(4, 5, 70);
        addEdge(5, 6, 60);
        addEdge(6, 7, 40);
        addEdge(6, 8, 90);
        addEdge(6, 9, 220);
        addEdge(5, 10, 180);
        addEdge(10, 9, 150);
        addEdge(7, 11, 100);
        addEdge(11, 12, 120);
        addEdge(8, 12, 130);
        addEdge(9, 14, 170);
        addEdge(13, 14, 80);
    }
    
    void addEdge(int a, int b, int d) {
        matrix[a][b] = d;
        matrix[b][a] = d;
    }
    
    void showPlaces() {
        setColor(14);
        cout << "\n============== CAMPUS LOCATIONS ==============\n";
        setColor(11);
        for(int i=0; i<15; i++) {
            cout << "  " << i+1 << ". " << places[i] << "\n";
        }
        setColor(7);
    }
    
    void bfs(int start) {
        if(start < 0 || start >= 15) {
            setColor(12);
            cout << "Invalid location!\n";
            setColor(7);
            return;
        }
        
        setColor(14);
        cout << "\n========== BFS TRAVERSAL ==========\n";
        cout << "Starting from: " << places[start] << "\n";
        cout << "----------------------------------\n";
        setColor(10);
        
        bool visited[15] = {false};
        queue<int> q;
        
        visited[start] = true;
        q.push(start);
        
        cout << "Order: ";
        
        while(!q.empty()) {
            int current = q.front();
            q.pop();
            
            cout << places[current];
            if(!q.empty()) cout << " -> ";
            
            for(int i=0; i<15; i++) {
                if(matrix[current][i] > 0 && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }
        cout << "\n";
        setColor(7);
    }
    
    void dfs(int start) {
        if(start < 0 || start >= 15) {
            setColor(12);
            cout << "Invalid location!\n";
            setColor(7);
            return;
        }
        
        setColor(14);
        cout << "\n========== DFS TRAVERSAL ==========\n";
        cout << "Starting from: " << places[start] << "\n";
        cout << "----------------------------------\n";
        setColor(11);
        
        bool visited[15] = {false};
        stack<int> s;
        
        s.push(start);
        
        cout << "Order: ";
        
        while(!s.empty()) {  // FIXED: Changed 'q' to 's'
            int current = s.top();
            s.pop();
            
            if(!visited[current]) {
                visited[current] = true;
                cout << places[current] << " ";
                
                for(int i=14; i>=0; i--) {
                    if(matrix[current][i] > 0 && !visited[i]) {
                        s.push(i);
                    }
                }
            }
        }
        cout << "\n";
        setColor(7);
    }
    
    void shortestPath(int s, int e) {
        if(s < 0 || s >= 15 || e < 0 || e >= 15) {
            setColor(12);
            cout << "Invalid location!\n";
            setColor(7);
            return;
        }
        
        setColor(14);
        cout << "\n========== SHORTEST PATH ==========\n";
        cout << "From: " << places[s] << "\n";
        cout << "To:   " << places[e] << "\n";
        cout << "----------------------------------\n";
        setColor(10);
        
        bool visited[15] = {false};
        int parent[15];
        queue<int> q;
        
        for(int i=0; i<15; i++) parent[i] = -1;
        
        visited[s] = true;
        q.push(s);
        
        while(!q.empty()) {
            int current = q.front();
            q.pop();
            
            if(current == e) break;
            
            for(int i=0; i<15; i++) {
                if(matrix[current][i] > 0 && !visited[i]) {
                    visited[i] = true;
                    parent[i] = current;
                    q.push(i);
                }
            }
        }
        
        if(!visited[e]) {
            setColor(12);
            cout << "No path found!\n";
            setColor(7);
            return;
        }
        
        // Show path
        vector<int> path;
        int current = e;
        int distance = 0;
        
        while(current != -1) {
            path.push_back(current);
            current = parent[current];
        }
        
        cout << "Path: ";
        for(int i=path.size()-1; i>=0; i--) {
            cout << places[path[i]];
            if(i > 0) {
                int d = matrix[path[i]][path[i-1]];
                distance += d;
                cout << " --" << d << "m--> ";
            }
        }
        
        setColor(14);
        cout << "\n\nTotal distance: " << distance << " meters\n";
        cout << "Number of stops: " << path.size() << "\n";
        setColor(7);
    }
    
    void showMap() {
        setColor(14);
        cout << "\n=========== CAMPUS MAP ===========\n";
        setColor(11);
        cout << "\n";
        cout << "Main Gate ----- Admin Block\n";
        cout << "    |               |\n";
        cout << " Parking      Civil Eng\n";
        cout << "    |               |\n";
        cout << " Medical ----- Electrical Eng\n";
        cout << "                  |\n";
        cout << "            Computer Science\n";
        cout << "                  |\n";
        cout << "               Library ----- Student Center\n";
        cout << "                  |               |   |   |\n";
        cout << "            Sports Complex   Cafe Aud Hostel\n";
        cout << "                  |               |   |   |\n";
        cout << "                  -------------   |   |   |\n";
        cout << "                            Masjid   |   |\n";
        cout << "                              |      |   |\n";
        cout << "                          Research --|   |\n";
        cout << "                                      |   |\n";
        cout << "                                      ----\n";
        setColor(7);
    }
    
    void showConnections() {
        setColor(14);
        cout << "\n======= LOCATION CONNECTIONS =======\n";
        setColor(11);
        
        for(int i=0; i<15; i++) {
            cout << "\n" << places[i] << ":\n";
            bool hasConnections = false;
            
            for(int j=0; j<15; j++) {
                if(matrix[i][j] > 0) {
                    cout << "  -> " << places[j] << " (" << matrix[i][j] << "m)\n";
                    hasConnections = true;
                }
            }
            
            if(!hasConnections) {
                cout << "  No connections\n";
            }
        }
        setColor(7);
    }
    
    void findPaths(int s, int e) {
        if(s < 0 || s >= 15 || e < 0 || e >= 15) {
            setColor(12);
            cout << "Invalid location!\n";
            setColor(7);
            return;
        }
        
        setColor(14);
        cout << "\n========= FIND ALL PATHS =========\n";
        cout << "From: " << places[s] << "\n";
        cout << "To:   " << places[e] << "\n";
        cout << "----------------------------------\n";
        setColor(10);
        
        bool visited[15] = {false};
        vector<int> current;
        vector<vector<int>> allPaths;
        
        dfsFindPaths(s, e, visited, current, allPaths);
        
        if(allPaths.empty()) {
            setColor(12);
            cout << "No paths found!\n";
            setColor(7);
            return;
        }
        
        cout << "Found " << allPaths.size() << " path(s):\n\n";
        
        for(int i=0; i<allPaths.size(); i++) {
            setColor(11);
            cout << "Path " << i+1 << ": ";
            setColor(10);
            
            int dist = 0;
            for(int j=0; j<allPaths[i].size(); j++) {
                cout << places[allPaths[i][j]];
                if(j < allPaths[i].size()-1) {
                    dist += matrix[allPaths[i][j]][allPaths[i][j+1]];
                    cout << " -> ";
                }
            }
            cout << " [Distance: " << dist << "m]\n";
        }
        setColor(7);
    }
    
    void analyzeGraph() {
        setColor(14);
        cout << "\n======== GRAPH ANALYSIS ========\n";
        setColor(11);
        
        int vertices = 15;
        int edges = 0;
        int minDegree = 100, maxDegree = 0;
        string minPlace, maxPlace;
        
        // Count edges and find degrees
        for(int i=0; i<15; i++) {
            int degree = 0;
            for(int j=0; j<15; j++) {
                if(matrix[i][j] > 0) degree++;
            }
            edges += degree;
            
            if(degree < minDegree) {
                minDegree = degree;
                minPlace = places[i];
            }
            if(degree > maxDegree) {
                maxDegree = degree;
                maxPlace = places[i];
            }
        }
        edges = edges / 2; // Undirected graph
        
        cout << "\nBasic Properties:\n";
        cout << "  Total locations: " << vertices << "\n";
        cout << "  Total paths: " << edges << "\n";
        
        cout << "\nConnectivity:\n";
        cout << "  Most connected: " << maxPlace << " (" << maxDegree << " connections)\n";
        cout << "  Least connected: " << minPlace << " (" << minDegree << " connections)\n";
        
        // Check connectivity
        bool visited[15] = {false};
        int count = 0;
        for(int i=0; i<15; i++) {
            if(!visited[i]) {
                count++;
                bfsConnect(i, visited);
            }
        }
        
        cout << "\nConnected Components: " << count << "\n";
        if(count == 1) {
            setColor(10);
            cout << "Graph is fully connected!\n";
        } else {
            setColor(12);
            cout << "Graph has " << count << " separate parts\n";
        }
        setColor(7);
    }
    
    void aboutProject() {
        setColor(14);
        cout << "\n========= ABOUT PROJECT =========\n";
        setColor(11);
        cout << "\nProject: UET Campus Path Finder\n";
        cout << "Course: CS-101 Discrete Mathematics\n";
        cout << "Track: Graph & Tree Algorithms\n";
        cout << "\nAlgorithms implemented:\n";
        cout << "  1. BFS (Breadth-First Search)\n";
        cout << "  2. DFS (Depth-First Search)\n";
        cout << "  3. Shortest Path Finding\n";
        cout << "  4. Multiple Path Finding\n";
        cout << "\nFeatures:\n";
        cout << "  - Real UET campus locations\n";
        cout << "  - Distance measurements\n";
        cout << "  - Graph theory analysis\n";
        setColor(14);
        cout << "\n=================================\n";
        setColor(7);
    }
    
private:
    void dfsFindPaths(int current, int end, bool visited[], 
                     vector<int>& currentPath, vector<vector<int>>& allPaths) {
        visited[current] = true;
        currentPath.push_back(current);
        
        if(current == end) {
            allPaths.push_back(currentPath);
        } else {
            for(int i=0; i<15; i++) {
                if(matrix[current][i] > 0 && !visited[i]) {
                    dfsFindPaths(i, end, visited, currentPath, allPaths);
                }
            }
        }
        
        visited[current] = false;
        currentPath.pop_back();
    }
    
    void bfsConnect(int start, bool visited[]) {
        queue<int> q;
        visited[start] = true;
        q.push(start);
        
        while(!q.empty()) {
            int current = q.front();
            q.pop();
            
            for(int i=0; i<15; i++) {
                if(matrix[current][i] > 0 && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }
    }
};

int main() {
    Graph campus;
    int choice;
    int start, end;
    
    do {
        clearScreen();
        printWelcome();
        printMainMenu();
        cin >> choice;
        
        switch(choice) {
            case 1:
                clearScreen();
                printWelcome();
                campus.showPlaces();
                break;
                
            case 2:
                clearScreen();
                printWelcome();
                campus.showPlaces();
                cout << "\n";
                setColor(14);
                cout << "Enter start location number (1-15): ";
                setColor(7);
                cin >> start;
                clearScreen();
                printWelcome();
                campus.bfs(start-1);
                break;
                
            case 3:
                clearScreen();
                printWelcome();
                campus.showPlaces();
                cout << "\n";
                setColor(14);
                cout << "Enter start location number (1-15): ";
                setColor(7);
                cin >> start;
                clearScreen();
                printWelcome();
                campus.dfs(start-1);
                break;
                
            case 4:
                clearScreen();
                printWelcome();
                campus.showPlaces();
                cout << "\n";
                setColor(14);
                cout << "Enter start location number (1-15): ";
                setColor(7);
                cin >> start;
                cout << "Enter end location number (1-15): ";
                cin >> end;
                clearScreen();
                printWelcome();
                campus.shortestPath(start-1, end-1);
                break;
                
            case 5:
                clearScreen();
                printWelcome();
                campus.showMap();
                break;
                
            case 6:
                clearScreen();
                printWelcome();
                campus.showConnections();
                break;
                
            case 7:
                clearScreen();
                printWelcome();
                campus.showPlaces();
                cout << "\n";
                setColor(14);
                cout << "Enter start location number (1-15): ";
                setColor(7);
                cin >> start;
                cout << "Enter end location number (1-15): ";
                cin >> end;
                clearScreen();
                printWelcome();
                campus.findPaths(start-1, end-1);
                break;
                
            case 8:
                clearScreen();
                printWelcome();
                campus.analyzeGraph();
                break;
                
            case 9:
                clearScreen();
                printWelcome();
                campus.aboutProject();
                break;
                
            case 0:
                clearScreen();
                setColor(14);
                cout << "\n=========================================\n";
                cout << "  Thank you for using Campus Path Finder!\n";
                cout << "  Goodbye!\n";
                cout << "=========================================\n";
                setColor(7);
                break;
                
            default:
                setColor(12);
                cout << "Invalid choice! Please try again.\n";
                setColor(7);
        }
        
        if(choice != 0) {
            cout << "\n";
            setColor(8);
            cout << "Press Enter to continue...";
            setColor(7);
            cin.ignore();
            cin.get();
        }
        
    } while(choice != 0);
    
    return 0;
}