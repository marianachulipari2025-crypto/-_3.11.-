#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

const int WIDTH = 5;
const int HEIGHT = 5;

struct Point {
    int x;
    int y;
};

struct ListNode {
    Point data;
    ListNode* next;
};

void pushToList(ListNode*& head, Point p) {
    ListNode* newNode = new ListNode{ p, head };
    head = newNode;
}

Point popFromList(ListNode*& head) {
    if (!head) return { -1, -1 };
    ListNode* temp = head;
    Point p = temp->data;
    head = head->next;
    delete temp;
    return p;
}

void printList(ListNode* head) {
    if (!head) {
        cout << "Список (шлях) порожній.\n";
        return;
    }
    cout << "Знайдений шлях (від кінця до початку): ";
    ListNode* curr = head;
    while (curr) {
        cout << "(" << curr->data.x << ", " << curr->data.y << ") ";
        curr = curr->next;
    }
    cout << endl;
}

void sortList(ListNode* head) {
    if (!head || !head->next) return;
    bool swapped;
    ListNode* ptr1;
    ListNode* lptr = nullptr;
    do {
        swapped = false;
        ptr1 = head;
        while (ptr1->next != lptr) {
            if (ptr1->data.x > ptr1->next->data.x ||
                (ptr1->data.x == ptr1->next->data.x && ptr1->data.y > ptr1->next->data.y)) {
                swap(ptr1->data, ptr1->next->data);
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
}

void clearList(ListNode*& head) {
    while (head != nullptr) {
        popFromList(head);
    }
}

bool findMazePath(int maze[HEIGHT][WIDTH], int x, int y, int targetX, int targetY, bool visited[HEIGHT][WIDTH], ListNode*& path) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || visited[y][x] || maze[y][x] == 0) {
        return false;
    }

    visited[y][x] = true;
    pushToList(path, { x, y });

    if (x == targetX && y == targetY) {
        return true;
    }

    if (findMazePath(maze, x, y - 1, targetX, targetY, visited, path)) return true;
    if (findMazePath(maze, x + 1, y, targetX, targetY, visited, path)) return true;
    if (findMazePath(maze, x, y + 1, targetX, targetY, visited, path)) return true;
    if (findMazePath(maze, x - 1, y, targetX, targetY, visited, path)) return true;

    popFromList(path);
    return false;
}

void saveMazeToFile(int maze[HEIGHT][WIDTH], const string& filename) {
    ofstream out(filename);
    if (!out) {
        cout << "Помилка збереження файлу.\n";
        return;
    }
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            out << maze[y][x] << " ";
        }
        out << "\n";
    }
    out.close();
    cout << "Лабіринт збережено у файл " << filename << endl;
}

void loadMazeFromFile(int maze[HEIGHT][WIDTH], const string& filename) {
    ifstream in(filename);
    if (!in) {
        cout << "Помилка завантаження файлу. Створіть спочатку тестовий лабіринт.\n";
        return;
    }
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            in >> maze[y][x];
        }
    }
    in.close();
    cout << "Лабіринт успішно завантажено з файлу " << filename << endl;
}

int getValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) break;
        cout << "Помилка! Введіть коректне число.\n";
        cin.clear();
        while (cin.get() != '\n');
    }
    return value;
}

void printMaze(int maze[HEIGHT][WIDTH]) {
    cout << "\nПоточна матриця лабіринту (1 - прохід, 0 - стіна):\n";
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            cout << maze[y][x] << " ";
        }
        cout << "\n";
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int maze[HEIGHT][WIDTH] = { 0 };
    ListNode* pathStack = nullptr;

    int choice;
    do {
        cout << "\n--- МЕНЮ (Робота зі Списком) ---\n";
        cout << "1. Створити/скинути тестову матрицю лабіринту\n";
        cout << "2. Вивести матрицю лабіринту на екран\n";
        cout << "3. Знайти шлях та записати у список (динамічний стек)\n";
        cout << "4. Переглянути елементи списку (знайдений шлях)\n";
        cout << "5. Вилучити елемент зі списку (ручне тестування стеку)\n";
        cout << "6. Сортувати список за координатами\n";
        cout << "7. Зберегти структуру лабіринту у файл\n";
        cout << "8. Завантажити структуру лабіринту з файлу\n";
        cout << "0. Вихід\n";

        choice = getValidInt("Оберіть опцію: ");

        switch (choice) {
        case 1:
            for (int y = 0; y < HEIGHT; ++y) {
                for (int x = 0; x < WIDTH; ++x) {
                    maze[y][x] = 0;
                }
            }
            maze[0][0] = 1; maze[0][1] = 1; maze[1][1] = 1;
            maze[2][1] = 1; maze[2][2] = 1; maze[3][2] = 1;
            maze[3][3] = 1; maze[4][3] = 1; maze[4][4] = 1;
            cout << "Тестову матрицю успішно створено.\n";
            break;

        case 2:
            printMaze(maze);
            break;

        case 3: {
            clearList(pathStack); 
            bool visited[HEIGHT][WIDTH] = { false };

            int startX = getValidInt("Вхід X (0-4): ");
            int startY = getValidInt("Вхід Y (0-4): ");
            int endX = getValidInt("Вихід X (0-4): ");
            int endY = getValidInt("Вихід Y (0-4): ");

            bool success = findMazePath(maze, startX, startY, endX, endY, visited, pathStack);
            if (success) {
                cout << "Шлях знайдено і записано в динамічний список!\n";
            }
            else {
                cout << "Не вдалося знайти шлях для цих координат.\n";
            }
            break;
        }
        case 4:
            printList(pathStack);
            break;

        case 5: {
            Point p = popFromList(pathStack);
            if (p.x == -1 && p.y == -1) {
                cout << "Неможливо вилучити: список порожній.\n";
            }
            else {
                cout << "Вилучено елемент: (" << p.x << ", " << p.y << ")\n";
            }
            break;
        }
        case 6:
            sortList(pathStack);
            cout << "Список відсортовано за зростанням координат.\n";
            break;

        case 7: {
            string filename;
            cout << "Введіть назву файлу для збереження (наприклад, maze.txt): ";
            cin >> filename;
            saveMazeToFile(maze, filename);
            break;
        }
        case 8: {
            string filename;
            cout << "Введіть назву файлу для завантаження: ";
            cin >> filename;
            loadMazeFromFile(maze, filename);
            break;
        }
        case 0:
            cout << "Програму завершено.\n";
            break;

        default:
            cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    } while (choice != 0);

    clearList(pathStack);
    return 0;
}