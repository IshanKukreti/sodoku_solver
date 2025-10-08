#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

// ---------- STACK ----------
struct Stack {
    int top;
    int row[100], col[100], val[100];
} sudokuStack;

void push(int row, int col, int val) {
    sudokuStack.top++;
    sudokuStack.row[sudokuStack.top] = row;
    sudokuStack.col[sudokuStack.top] = col;
    sudokuStack.val[sudokuStack.top] = val;
}

void pop(int *row, int *col, int *val) {
    *row = sudokuStack.row[sudokuStack.top];
    *col = sudokuStack.col[sudokuStack.top];
    *val = sudokuStack.val[sudokuStack.top];
    sudokuStack.top--;
}

// ---------- QUEUE ----------
struct Queue {
    int front, rear;
    int row[100], col[100];
} sudokuQueue;

void enqueue(int row, int col) {
    sudokuQueue.rear++;
    sudokuQueue.row[sudokuQueue.rear] = row;
    sudokuQueue.col[sudokuQueue.rear] = col;
}

void dequeue(int *row, int *col) {
    *row = sudokuQueue.row[sudokuQueue.front];
    *col = sudokuQueue.col[sudokuQueue.front];
    sudokuQueue.front++;
}

// ---------- LINKED LIST ----------
struct Node {
    int row, col;
    struct Node *next;
};

struct Node *head = NULL;

void insertNode(int row, int col) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->row = row;
    newNode->col = col;
    newNode->next = head;
    head = newNode;
}

// ---------- PRIORITY QUEUE ----------
struct PriorityCell {
    int row, col, count;
};

struct PriorityQueue {
    struct PriorityCell arr[100];
    int size;
} sudokuPQ;

void swapCells(struct PriorityCell *a, struct PriorityCell *b) {
    struct PriorityCell temp = *a;
    *a = *b;
    *b = temp;
}

void pushPQ(int row, int col, int count) {
    sudokuPQ.size++;
    sudokuPQ.arr[sudokuPQ.size].row = row;
    sudokuPQ.arr[sudokuPQ.size].col = col;
    sudokuPQ.arr[sudokuPQ.size].count = count;

    int i = sudokuPQ.size;
    while (i > 1 && sudokuPQ.arr[i].count < sudokuPQ.arr[i / 2].count) {
        swapCells(&sudokuPQ.arr[i], &sudokuPQ.arr[i / 2]);
        i /= 2;
    }
}

struct PriorityCell popPQ() {
    struct PriorityCell root = sudokuPQ.arr[1];
    sudokuPQ.arr[1] = sudokuPQ.arr[sudokuPQ.size];
    sudokuPQ.size--;

    int i = 1;
    while (1) {
        int left = 2 * i, right = 2 * i + 1, smallest = i;
        if (left <= sudokuPQ.size && sudokuPQ.arr[left].count < sudokuPQ.arr[smallest].count)
            smallest = left;
        if (right <= sudokuPQ.size && sudokuPQ.arr[right].count < sudokuPQ.arr[smallest].count)
            smallest = right;
        if (smallest != i) {
            swapCells(&sudokuPQ.arr[i], &sudokuPQ.arr[smallest]);
            i = smallest;
        } else break;
    }
    return root;
}

// ---------- SUDOKU FUNCTIONS ----------
int sudokuGrid[SIZE][SIZE];

int isSafe(int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (sudokuGrid[row][i] == num || sudokuGrid[i][col] == num)
            return 0;
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (sudokuGrid[startRow + i][startCol + j] == num)
                return 0;
        }
    }
    return 1;
}

int countCandidates(int row, int col) {
    int count = 0;
    int num;
    for (num = 1; num <= 9; num++)
        if (isSafe(row, col, num))
            count++;
    return count;
}

int solveSudoku() {
    if (sudokuPQ.size == 0)
        return 1; // solved

    struct PriorityCell cell = popPQ();
    int row = cell.row, col = cell.col;
    int num;

    for (num = 1; num <= 9; num++) {
        if (isSafe(row, col, num)) {
            sudokuGrid[row][col] = num;
            push(row, col, num);  // push to stack

            if (solveSudoku())
                return 1;

            int r, c, v;
            pop(&r, &c, &v);      // backtrack
            sudokuGrid[row][col] = 0;
        }
    }
    return 0;
}

// ---------- MAIN ----------
int main() {
    sudokuStack.top = -1;
    sudokuQueue.front = 0;
    sudokuQueue.rear = -1;
    sudokuPQ.size = 0;

    printf("Enter Sudoku (9x9 grid, 0 for empty):\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            scanf("%d", &sudokuGrid[i][j]);
            if (sudokuGrid[i][j] == 0) {
                insertNode(i, j); // linked list
                enqueue(i, j);    // queue
                int count = countCandidates(i, j);
                pushPQ(i, j, count); // priority queue
            }
        }
    }

    if (solveSudoku()) {
        printf("\nSolved Sudoku:\n");
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++)
                printf("%d ", sudokuGrid[i][j]);
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}
