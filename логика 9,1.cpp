#include <iostream>
#include <queue>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <locale>
#include <windows.h>
#include <iomanip>

using namespace std;

//   ГЕНЕРАЦИЯ ГРАФА  

vector<vector<int>> generateAdjacencyMatrix(int n) {
    vector<vector<int>> matrix(n, vector<int>(n, 0));
    srand((unsigned)time(NULL));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int random_value = rand() % 2;
            matrix[i][j] = random_value;
            matrix[j][i] = random_value;
        }
    }
    return matrix;
}

//   ВЫВОД МАТРИЦЫ СМЕЖНОСТИ  

void printMatrix(const vector<vector<int>>& matrix, int n) {
    cout << "\nМатрица смежности:\n";
    cout << "   |";
    for (int i = 0; i < n; i++) cout << setw(3) << i;
    cout << "\n";
    cout << "----";
    for (int i = 0; i < n; i++) cout << "---";
    cout << "\n";
    for (int i = 0; i < n; i++) {
        cout << setw(2) << i << " |";
        for (int j = 0; j < n; j++) cout << setw(3) << matrix[i][j];
        cout << "\n";
    }
}

//   СПИСКИ СМЕЖНОСТИ  

struct Node {
    int vertex;
    Node* next;
    Node(int v) : vertex(v), next(nullptr) {}
};

vector<Node*> createAdjacencyList(const vector<vector<int>>& matrix, int n) {
    vector<Node*> adjList(n, nullptr);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 1) {
                Node* newNode = new Node(j);
                newNode->next = adjList[i];
                adjList[i] = newNode;
            }
        }
    }
    return adjList;
}

void printAdjacencyList(const vector<Node*>& adjList, int n) {
    cout << "\nСписки смежности:\n";
    for (int i = 0; i < n; i++) {
        cout << "Вершина " << i << ": ";
        Node* temp = adjList[i];
        while (temp != nullptr) {
            cout << temp->vertex;
            temp = temp->next;
            if (temp != nullptr) cout << "; ";
        }
        cout << "\n";
    }
}

void freeAdjList(vector<Node*>& adjList, int n) {
    for (int i = 0; i < n; i++) {
        Node* temp = adjList[i];
        while (temp != nullptr) {
            Node* toDelete = temp;
            temp = temp->next;
            delete toDelete;
        }
    }
    adjList.clear();
}

//   BFSD — МАТРИЦА СМЕЖНОСТИ  

vector<int> BFSD_matrix(const vector<vector<int>>& matrix, int n, int startVertex,
    int& operationCount, double& timeSpent) {
    vector<int> DIST(n, -1);
    operationCount = 0;

    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    queue<int> q;
    q.push(startVertex);
    DIST[startVertex] = 0;
    operationCount++;

    cout << "\nПорядок обхода вершин (матрица): ";
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        cout << current << " ";

        for (int i = 0; i < n; i++) {
            operationCount++;
            if (matrix[current][i] == 1 && DIST[i] == -1) {
                q.push(i);
                DIST[i] = DIST[current] + 1;
                operationCount += 2;
            }
        }
    }
    cout << "\n";

    QueryPerformanceCounter(&end);
    timeSpent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / frequency.QuadPart;

    return DIST;
}

//   BFSD — СПИСКИ СМЕЖНОСТИ  

vector<int> BFSD_adjList(const vector<Node*>& adjList, int n, int startVertex,
    int& operationCount, double& timeSpent) {
    vector<int> DIST(n, -1);
    operationCount = 0;

    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    queue<int> q;
    q.push(startVertex);
    DIST[startVertex] = 0;
    operationCount++;

    cout << "\nПорядок обхода вершин (списки): ";
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        cout << current << " ";

        Node* temp = adjList[current];
        while (temp != nullptr) {
            operationCount++;
            int neighbor = temp->vertex;
            if (DIST[neighbor] == -1) {
                q.push(neighbor);
                DIST[neighbor] = DIST[current] + 1;
                operationCount += 2;
            }
            temp = temp->next;
        }
    }
    cout << "\n";

    QueryPerformanceCounter(&end);
    timeSpent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / frequency.QuadPart;

    return DIST;
}

//   DFSD — МАТРИЦА СМЕЖНОСТИ  

void DFSD_recursive_matrix(const vector<vector<int>>& matrix, int n, int current,
    vector<int>& DIST, vector<int>& visited, int& operationCount) {
    visited[current] = 1;
    operationCount++;
    cout << current << " ";

    for (int i = 0; i < n; i++) {
        operationCount++;
        if (matrix[current][i] == 1 && !visited[i]) {
            if (DIST[i] == -1 || DIST[current] + 1 < DIST[i]) {
                DIST[i] = DIST[current] + 1;
                operationCount++;
            }
            DFSD_recursive_matrix(matrix, n, i, DIST, visited, operationCount);
        }
    }
}

vector<int> DFSD_matrix(const vector<vector<int>>& matrix, int n, int startVertex,
    int& operationCount, double& timeSpent) {
    vector<int> DIST(n, -1);
    vector<int> visited(n, 0);
    operationCount = 0;
    DIST[startVertex] = 0;

    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    cout << "\nПорядок обхода вершин (DFS): ";
    DFSD_recursive_matrix(matrix, n, startVertex, DIST, visited, operationCount);
    cout << "\n";

    QueryPerformanceCounter(&end);
    timeSpent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / frequency.QuadPart;

    return DIST;
}

//   DFSD — СПИСКИ СМЕЖНОСТИ  

void DFSD_recursive_adjList(const vector<Node*>& adjList, int n, int current,
    vector<int>& DIST, vector<int>& visited, int& operationCount) {
    visited[current] = 1;
    operationCount++;
    cout << current << " ";

    Node* temp = adjList[current];
    while (temp != nullptr) {
        operationCount++;
        int neighbor = temp->vertex;
        if (!visited[neighbor]) {
            if (DIST[neighbor] == -1 || DIST[current] + 1 < DIST[neighbor]) {
                DIST[neighbor] = DIST[current] + 1;
                operationCount++;
            }
            DFSD_recursive_adjList(adjList, n, neighbor, DIST, visited, operationCount);
        }
        temp = temp->next;
    }
}

vector<int> DFSD_adjList(const vector<Node*>& adjList, int n, int startVertex,
    int& operationCount, double& timeSpent) {
    vector<int> DIST(n, -1);
    vector<int> visited(n, 0);
    operationCount = 0;
    DIST[startVertex] = 0;

    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    cout << "\nПорядок обхода вершин (DFS списки): ";
    DFSD_recursive_adjList(adjList, n, startVertex, DIST, visited, operationCount);
    cout << "\n";

    QueryPerformanceCounter(&end);
    timeSpent = (double)(end.QuadPart - start.QuadPart) * 1000.0 / frequency.QuadPart;

    return DIST;
}

//   ВЫВОД РАССТОЯНИЙ  

void printDistances(const vector<int>& DIST, int n, int startVertex) {
    cout << "\nРасстояния от вершины " << startVertex << ":\n";
    for (int i = 0; i < n; i++) {
        if (DIST[i] == -1)
            cout << "Вершина " << i << ": недостижима\n";
        else
            cout << "Вершина " << i << ": расстояние " << DIST[i] << "\n";
    }
}

//   МАТРИЦА РАССТОЯНИЙ (BFS)  

void printDistanceMatrix_BFS(const vector<vector<int>>& matrix, int n) {
    cout << "\nМатрица расстояний (BFS, по матрице смежности):\n";
    cout << "   |";
    for (int i = 0; i < n; i++) cout << setw(4) << i;
    cout << "\n";
    cout << "----";
    for (int i = 0; i < n; i++) cout << "----";
    cout << "\n";

    for (int s = 0; s < n; s++) {
        // Запускаем BFS от вершины s, но без вывода порядка обхода
        vector<int> DIST(n, -1);
        queue<int> q;
        q.push(s);
        DIST[s] = 0;

        while (!q.empty()) {
            int current = q.front();
            q.pop();
            for (int i = 0; i < n; i++) {
                if (matrix[current][i] == 1 && DIST[i] == -1) {
                    q.push(i);
                    DIST[i] = DIST[current] + 1;
                }
            }
        }

        // Печатаем строку расстояний от s
        cout << setw(2) << s << " |";
        for (int j = 0; j < n; j++) {
            if (DIST[j] == -1) cout << setw(4) << "no";
            else               cout << setw(4) << DIST[j];
        }
        cout << "\n";
    }
}

//   МАТРИЦА РАССТОЯНИЙ (DFS)  

void DFSD_matrix_silent(const vector<vector<int>>& matrix, int n, int current,
    vector<int>& DIST, vector<int>& visited) {
    visited[current] = 1;
    for (int i = 0; i < n; i++) {
        if (matrix[current][i] == 1 && !visited[i]) {
            if (DIST[i] == -1 || DIST[current] + 1 < DIST[i]) {
                DIST[i] = DIST[current] + 1;
            }
            DFSD_matrix_silent(matrix, n, i, DIST, visited);
        }
    }
}

void printDistanceMatrix_DFS(const vector<vector<int>>& matrix, int n) {
    cout << "\nМатрица расстояний (DFS, по матрице смежности):\n";
    cout << "   |";
    for (int i = 0; i < n; i++) cout << setw(4) << i;
    cout << "\n";
    cout << "----";
    for (int i = 0; i < n; i++) cout << "----";
    cout << "\n";

    for (int s = 0; s < n; s++) {
        vector<int> DIST(n, -1);
        vector<int> visited(n, 0);
        DIST[s] = 0;

        DFSD_matrix_silent(matrix, n, s, DIST, visited);

        cout << setw(2) << s << " |";
        for (int j = 0; j < n; j++) {
            if (DIST[j] == -1) cout << setw(4) << "no";
            else               cout << setw(4) << DIST[j];
        }
        cout << "\n";
    }
}

//   MAIN  

int main() {
    setlocale(LC_ALL, "Russian");

    int n, startVertex;
    cout << "Введите количество вершин в графе: ";
    cin >> n;
    if (n <= 0) {
        cout << "Ошибка: количество вершин должно быть положительным!\n";
        return 1;
    }

    cout << "\n1.1: Генерация матрицы смежности";
    vector<vector<int>> matrix = generateAdjacencyMatrix(n);
    printMatrix(matrix, n);

    vector<Node*> adjList = createAdjacencyList(matrix, n);
    printAdjacencyList(adjList, n);

    cout << "\nВведите стартовую вершину (0-" << n - 1 << "): ";
    cin >> startVertex;
    if (startVertex < 0 || startVertex >= n) {
        cout << "Ошибка: стартовая вершина должна быть в диапазоне 0-" << n - 1 << "!\n";
        freeAdjList(adjList, n);
        return 1;
    }

    int opsBFS_matrix = 0, opsBFS_list = 0, opsDFS_matrix = 0, opsDFS_list = 0;
    double timeBFS_matrix = 0, timeBFS_list = 0, timeDFS_matrix = 0, timeDFS_list = 0;

    // 1.2: BFSD для матрицы
    cout << "\n1.2: Поиск расстояний (матрица смежности)";
    vector<int> distances_matrix = BFSD_matrix(matrix, n, startVertex,
        opsBFS_matrix, timeBFS_matrix);
    printDistances(distances_matrix, n, startVertex);
    cout << "Время выполнения: " << fixed << setprecision(4)
        << timeBFS_matrix << " мс\n";
    cout << "Количество операций: " << opsBFS_matrix << "\n";

    // 1.3: BFSD для списков
    cout << "\n1.3: Поиск расстояний (списки смежности)";
    vector<int> distances_list = BFSD_adjList(adjList, n, startVertex,
        opsBFS_list, timeBFS_list);
    printDistances(distances_list, n, startVertex);
    cout << "Время выполнения: " << fixed << setprecision(4)
        << timeBFS_list << " мс\n";
    cout << "Количество операций: " << opsBFS_list << "\n";

    // 2.1: DFSD для матрицы
    cout << "\n2.1: Поиск расстояний (DFS, матрица)";
    vector<int> distances_dfs_matrix = DFSD_matrix(matrix, n, startVertex,
        opsDFS_matrix, timeDFS_matrix);
    printDistances(distances_dfs_matrix, n, startVertex);
    cout << "Время выполнения: " << fixed << setprecision(4)
        << timeDFS_matrix << " мс\n";
    cout << "Количество операций: " << opsDFS_matrix << "\n";

    // 2.2: DFSD для списков
    cout << "\n2.2: Поиск расстояний (DFS, списки)";
    vector<int> distances_dfs_list = DFSD_adjList(adjList, n, startVertex,
        opsDFS_list, timeDFS_list);
    printDistances(distances_dfs_list, n, startVertex);
    cout << "Время выполнения: " << fixed << setprecision(4)
        << timeDFS_list << " мс\n";
    cout << "Количество операций: " << opsDFS_list << "\n";

    // Проверка совпадения BFS
    bool resultsMatch = true;
    for (int i = 0; i < n; i++) {
        if (distances_matrix[i] != distances_list[i]) {
            resultsMatch = false;
            break;
        }
    }
    cout << "\n";
    if (resultsMatch)
        cout << "Результаты BFS для матрицы и списков совпадают!\n";
    else
        cout << "Ошибка: результаты BFS не совпадают!\n";

    //   НОВОЕ: МАТРИЦЫ РАССТОЯНИЙ  

    printDistanceMatrix_BFS(matrix, n);
    printDistanceMatrix_DFS(matrix, n);

    freeAdjList(adjList, n);
    return 0;
}
