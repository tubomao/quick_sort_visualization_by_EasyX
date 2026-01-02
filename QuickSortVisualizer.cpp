// ======================================================
// File: QuickSortVisualizer.cpp
// Description: Enhanced Quick Sort Algorithm Visualizer
// Compiler: MinGW/GCC
// Graphics Library: EasyX Graphics Library
// ======================================================

#ifdef __MINGW32__
#include <stdio.h>
extern "C" {
    FILE* __imp___iob_func(void) {
        return __iob_func();
    }
}
#endif

#include <iostream>
#include <string>
#include <sstream>
#include <stack>
#include <utility>
#include <windows.h>
#include <iomanip>
#include "../graphics.h"
#include <conio.h>

using namespace std;

// ======================================================
// Constants & Configuration
// ======================================================
const int ARRAY_SIZE = 10;
const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 800;
const int BASE_DELAY = 800;
const int FAST_DELAY = 200;

// 颜色常量定义（如果EasyX没有定义）
#ifndef LIGHTYELLOW
#define LIGHTYELLOW RGB(255, 255, 128)
#endif
#ifndef LIGHTCYAN
#define LIGHTCYAN RGB(128, 255, 255)
#endif
#ifndef LIGHTMAGENTA
#define LIGHTMAGENTA RGB(255, 128, 255)
#endif

// ======================================================
// Enhanced Data Structure
// ======================================================
struct Element {
    int value;
    int state;
    int currentIndex;
    bool isHighlighted;
    
    Element() : value(0), state(0), currentIndex(0), isHighlighted(false) {}
    Element(int val, int idx) : value(val), state(0), currentIndex(idx), isHighlighted(false) {}
};

struct PartitionInfo {
    int left;
    int right;
    int pivotIndex;
    int pivotValue;
    PartitionInfo(int l, int r, int pi, int pv) : left(l), right(r), pivotIndex(pi), pivotValue(pv) {}
};

// ======================================================
// Global Variables for Animation Control
// ======================================================
bool isPaused = false;
bool stepByStep = false;
int animationSpeed = 1;
int totalComparisons = 0;
int totalSwaps = 0;
double totalTime = 0;
char currentStep[200] = "Ready to start";
PartitionInfo currentPartition(-1, -1, -1, 0);
int leftPointer = -1;
int rightPointer = -1;

// ======================================================
// Color Definitions
// ======================================================
COLORREF getColorForState(int state) {
    switch(state) {
        case 0: return RGB(220, 220, 220);  // Normal
        case 1: return RGB(255, 215, 0);    // Pivot - Gold
        case 2: return RGB(255, 87, 51);    // Current - Red-Orange
        case 3: return RGB(0, 191, 255);    // Comparing - Deep Sky Blue
        case 4: return RGB(50, 205, 50);    // Swapping - Lime Green
        case 5: return RGB(30, 144, 255);   // Sorted - Dodger Blue
        case 6: return RGB(138, 43, 226);   // Partition - Blue Violet
        default: return WHITE;
    }
}

// ======================================================
// Utility Functions
// ======================================================
void drawText(int x, int y, const char* text, int color = WHITE) {
    // 保存当前颜色
    int oldColor = gettextcolor();
    settextcolor(color);
    outtextxy(x, y, text);
    settextcolor(oldColor);
}

void drawText(int x, int y, int number, int color = WHITE) {
    char buffer[20];
    sprintf(buffer, "%d", number);
    drawText(x, y, buffer, color);
}

// ======================================================
// Drawing Functions
// ======================================================
void DrawElement(int x, int y, int width, int height, Element elem) {
    // Draw the bar
    COLORREF fillColor = getColorForState(elem.state);
    COLORREF borderColor = RGB(50, 50, 50);
    
    if (elem.isHighlighted) {
        borderColor = YELLOW;
        setlinecolor(YELLOW);
        setlinestyle(PS_SOLID, 3);
    } else {
        setlinecolor(borderColor);
        setlinestyle(PS_SOLID, 1);
    }
    
    setfillcolor(fillColor);
    solidrectangle(x, y, x + width, y + height);
    rectangle(x, y, x + width, y + height);
    
    // Draw value
    char valueText[20];
    sprintf(valueText, "%d", elem.value);
    
    // 计算文本宽度和高度（使用textheight）
    int textX = x + width/2 - textwidth(valueText)/2;
    int textY = y + height/2 - textheight(valueText)/2;
    drawText(textX, textY, valueText, WHITE);
    
    // Draw index
    char indexText[20];
    sprintf(indexText, "[%d]", elem.currentIndex);
    int indexX = x + width/2 - textwidth(indexText)/2;
    int indexY = y + height + 5;
    drawText(indexX, indexY, indexText, LIGHTCYAN);
    
    // If this is the pivot, draw a special marker
    if (elem.state == 1) {
        char pivotText[] = "PIVOT";
        int pivotX = x + width/2 - textwidth(pivotText)/2;
        int pivotY = y - 25;
        drawText(pivotX, pivotY, pivotText, YELLOW);
    }
    
    // Draw pointers if applicable
    if (elem.currentIndex == leftPointer) {
        char pointerText[] = "LEFT";
        int pointerX = x + width/2 - textwidth(pointerText)/2;
        int pointerY = y - 50;
        drawText(pointerX, pointerY, pointerText, GREEN);
        
        // Draw arrow
        setlinecolor(GREEN);
        setlinestyle(PS_SOLID, 2);
        line(x + width/2, y - 20, x + width/2, y - 5);
        line(x + width/2, y - 5, x + width/2 - 5, y - 10);
        line(x + width/2, y - 5, x + width/2 + 5, y - 10);
    }
    
    if (elem.currentIndex == rightPointer) {
        char pointerText[] = "RIGHT";
        int pointerX = x + width/2 - textwidth(pointerText)/2;
        int pointerY = y - 50;
        drawText(pointerX, pointerY, pointerText, RED);
        
        // Draw arrow
        setlinecolor(RED);
        setlinestyle(PS_SOLID, 2);
        line(x + width/2, y - 20, x + width/2, y - 5);
        line(x + width/2, y - 5, x + width/2 - 5, y - 10);
        line(x + width/2, y - 5, x + width/2 + 5, y - 10);
    }
}

void DrawLegend() {
    int startX = 50;
    int startY = 50;
    int boxSize = 25;
    int spacing = 20;
    
    // Title
    drawText(startX, startY - 30, "COLOR LEGEND:", LIGHTBLUE);
    
    // Normal
    setfillcolor(getColorForState(0));
    solidrectangle(startX, startY, startX + boxSize, startY + boxSize);
    setlinecolor(DARKGRAY);
    rectangle(startX, startY, startX + boxSize, startY + boxSize);
    drawText(startX + boxSize + 10, startY + 5, "Normal", WHITE);
    
    // Pivot
    setfillcolor(getColorForState(1));
    solidrectangle(startX, startY + boxSize + spacing, startX + boxSize, startY + 2*boxSize + spacing);
    rectangle(startX, startY + boxSize + spacing, startX + boxSize, startY + 2*boxSize + spacing);
    drawText(startX + boxSize + 10, startY + boxSize + spacing + 5, "Pivot", WHITE);
    
    // Current
    setfillcolor(getColorForState(2));
    solidrectangle(startX, startY + 2*(boxSize + spacing), startX + boxSize, startY + 3*boxSize + 2*spacing);
    rectangle(startX, startY + 2*(boxSize + spacing), startX + boxSize, startY + 3*boxSize + 2*spacing);
    drawText(startX + boxSize + 10, startY + 2*(boxSize + spacing) + 5, "Current", WHITE);
    
    // Comparing
    setfillcolor(getColorForState(3));
    solidrectangle(startX + 200, startY, startX + 200 + boxSize, startY + boxSize);
    rectangle(startX + 200, startY, startX + 200 + boxSize, startY + boxSize);
    drawText(startX + 200 + boxSize + 10, startY + 5, "Comparing", WHITE);
    
    // Swapping
    setfillcolor(getColorForState(4));
    solidrectangle(startX + 200, startY + boxSize + spacing, startX + 200 + boxSize, startY + 2*boxSize + spacing);
    rectangle(startX + 200, startY + boxSize + spacing, startX + 200 + boxSize, startY + 2*boxSize + spacing);
    drawText(startX + 200 + boxSize + 10, startY + boxSize + spacing + 5, "Swapping", WHITE);
    
    // Sorted
    setfillcolor(getColorForState(5));
    solidrectangle(startX + 200, startY + 2*(boxSize + spacing), startX + 200 + boxSize, startY + 3*boxSize + 2*spacing);
    rectangle(startX + 200, startY + 2*(boxSize + spacing), startX + 200 + boxSize, startY + 3*boxSize + 2*spacing);
    drawText(startX + 200 + boxSize + 10, startY + 2*(boxSize + spacing) + 5, "Sorted", WHITE);
}

void DrawControlPanel() {
    int panelX = WINDOW_WIDTH - 250;
    int panelY = 50;
    
    setfillcolor(RGB(40, 40, 40));
    solidrectangle(panelX, panelY, WINDOW_WIDTH - 20, 200);
    setlinecolor(LIGHTGRAY);
    rectangle(panelX, panelY, WINDOW_WIDTH - 20, 200);
    
    drawText(panelX + 10, panelY + 10, "CONTROLS:", YELLOW);
    drawText(panelX + 10, panelY + 40, "SPACE: Pause/Resume", WHITE);
    drawText(panelX + 10, panelY + 70, "S: Step by Step", WHITE);
    drawText(panelX + 10, panelY + 100, "+/-: Speed Up/Down", WHITE);
    drawText(panelX + 10, panelY + 130, "R: Restart", WHITE);
    drawText(panelX + 10, panelY + 160, "ESC: Exit", WHITE);
}

void DrawCurrentStep() {
    int centerX = WINDOW_WIDTH / 2;
    int stepY = 120;
    
    // Draw background
    setfillcolor(RGB(30, 30, 50));
    solidrectangle(centerX - 300, stepY - 20, centerX + 300, stepY + 40);
    setlinecolor(LIGHTCYAN);
    rectangle(centerX - 300, stepY - 20, centerX + 300, stepY + 40);
    
    // Draw step text
    int textWidth = textwidth(currentStep);
    drawText(centerX - textWidth/2, stepY, currentStep, LIGHTGREEN);
}

void DrawArrayVisualization(Element arr[]) {
    cleardevice();
    
    // Draw title
    drawText(WINDOW_WIDTH/2 - textwidth("QUICK SORT VISUALIZER")/2, 10, 
             "QUICK SORT VISUALIZER", LIGHTCYAN);
    
    // Draw current step
    DrawCurrentStep();
    
    // Draw legend and controls
    DrawLegend();
    DrawControlPanel();
    
    // Calculate dimensions for array visualization
    int maxBarHeight = 400;
    int startY = 200;
    int spacing = 10;
    int totalWidth = WINDOW_WIDTH - 300;
    int barWidth = (totalWidth - (ARRAY_SIZE + 1) * spacing) / ARRAY_SIZE;
    
    // Find maximum value for scaling
    int maxVal = arr[0].value;
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i].value > maxVal) {
            maxVal = arr[i].value;
        }
    }
    
    // Draw each element
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int barHeight = (int)((double)arr[i].value / maxVal * maxBarHeight);
        int x = spacing + i * (barWidth + spacing);
        int y = startY + maxBarHeight - barHeight;
        
        // Highlight partition area
        if (currentPartition.left != -1 && i >= currentPartition.left && i <= currentPartition.right) {
            setfillcolor(RGB(40, 40, 80));
            solidrectangle(x - 5, startY - 30, x + barWidth + 5, startY + maxBarHeight + 30);
            
            // Draw partition info
            if (i == currentPartition.left) {
                char partitionText[50];
                sprintf(partitionText, "Partition [%d-%d]", currentPartition.left, currentPartition.right);
                drawText(x - 50, startY - 60, partitionText, LIGHTMAGENTA);
            }
        }
        
        // Draw the element
        DrawElement(x, y, barWidth, barHeight, arr[i]);
    }
    
    // Draw statistics
    int statsY = startY + maxBarHeight + 60;
    char statsText[200];
    sprintf(statsText, "Comparisons: %d | Swaps: %d | Time: %.2f ms", 
            totalComparisons, totalSwaps, totalTime);
    drawText(WINDOW_WIDTH/2 - textwidth(statsText)/2, statsY, statsText, LIGHTGREEN);
    
    // Draw current array state
    stringstream ss;
    ss << "Current Array: [";
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (arr[i].state == 5) {
            ss << "{" << arr[i].value << "}";
        } else {
            ss << arr[i].value;
        }
        if (i < ARRAY_SIZE - 1) ss << ", ";
    }
    ss << "]";
    
    string arrText = ss.str();
    drawText(WINDOW_WIDTH/2 - textwidth(arrText.c_str())/2, statsY + 30, 
             arrText.c_str(), LIGHTYELLOW);
}

void WaitForNextStep() {
    if (stepByStep) {
        char prompt[] = "Press SPACE to continue...";
        drawText(WINDOW_WIDTH/2 - textwidth(prompt)/2, WINDOW_HEIGHT - 40, 
                 prompt, LIGHTRED);
        
        while (true) {
            if (kbhit()) {
                int key = getch();
                if (key == ' ') break;
                if (key == 27) {
                    closegraph();
                    exit(0);
                }
                if (key == 'r' || key == 'R') {
                    return;
                }
            }
            Sleep(50);
        }
    } else {
        int delay = BASE_DELAY;
        if (animationSpeed == 2) delay = FAST_DELAY;
        else if (animationSpeed == 3) delay = BASE_DELAY * 2;
        
        Sleep(delay);
    }
}

// ======================================================
// Enhanced Sorting Visualization
// ======================================================
void ResetStates(Element arr[]) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i].state = 0;
        arr[i].isHighlighted = false;
    }
    leftPointer = -1;
    rightPointer = -1;
}

void SwapElements(Element &a, Element &b) {
    int tempIndex = a.currentIndex;
    a.currentIndex = b.currentIndex;
    b.currentIndex = tempIndex;
    
    Element temp = a;
    a = b;
    b = temp;
    
    a.state = 4;
    b.state = 4;
    
    totalSwaps++;
}

void VisualizeQuickSort(Element arr[]) {
    totalComparisons = 0;
    totalSwaps = 0;
    DWORD startTime = GetTickCount();
    
    stack<pair<int, int>> sortStack;
    sortStack.push({0, ARRAY_SIZE - 1});
    
    while (!sortStack.empty()) {
        if (kbhit()) {
            int key = getch();
            if (key == ' ') isPaused = !isPaused;
            if (key == 's' || key == 'S') stepByStep = !stepByStep;
            if (key == '+') animationSpeed = min(3, animationSpeed + 1);
            if (key == '-') animationSpeed = max(1, animationSpeed - 1);
            if (key == 27) {
                closegraph();
                exit(0);
            }
        }
        
        if (isPaused) {
            sprintf(currentStep, "PAUSED - Press SPACE to continue");
            DrawArrayVisualization(arr);
            Sleep(100);
            continue;
        }
        
        auto [low, high] = sortStack.top();
        sortStack.pop();
        
        if (low >= high) {
            if (low == high) {
                arr[low].state = 5;
                arr[low].isHighlighted = true;
                sprintf(currentStep, "Element at position %d is sorted", low);
                DrawArrayVisualization(arr);
                WaitForNextStep();
            }
            continue;
        }
        
        // Select pivot
        int pivotIdx = low;
        arr[pivotIdx].state = 1;
        arr[pivotIdx].isHighlighted = true;
        currentPartition = PartitionInfo(low, high, pivotIdx, arr[pivotIdx].value);
        
        sprintf(currentStep, "Selecting pivot at position %d (value = %d)", 
                pivotIdx, arr[pivotIdx].value);
        DrawArrayVisualization(arr);
        WaitForNextStep();
        
        int i = low;
        int j = high;
        leftPointer = i;
        rightPointer = j;
        
        ResetStates(arr);
        arr[pivotIdx].state = 1;
        arr[pivotIdx].isHighlighted = true;
        
        while (i < j) {
            // Move j to the left
            while (i < j) {
                arr[j].state = 3;
                sprintf(currentStep, "Comparing RIGHT pointer (position %d, value = %d) with pivot", 
                        j, arr[j].value);
                DrawArrayVisualization(arr);
                WaitForNextStep();
                
                totalComparisons++;
                if (arr[j].value >= arr[pivotIdx].value) {
                    arr[j].state = 0;
                    j--;
                    rightPointer = j;
                } else {
                    break;
                }
            }
            
            if (i < j) {
                arr[i].state = 4;
                arr[j].state = 4;
                sprintf(currentStep, "Moving element from position %d to position %d", j, i);
                DrawArrayVisualization(arr);
                WaitForNextStep();
                
                arr[i] = arr[j];
                arr[i].currentIndex = i;
                arr[i].state = 0;
                
                i++;
                leftPointer = i;
            }
            
            // Move i to the right
            while (i < j) {
                arr[i].state = 3;
                sprintf(currentStep, "Comparing LEFT pointer (position %d, value = %d) with pivot", 
                        i, arr[i].value);
                DrawArrayVisualization(arr);
                WaitForNextStep();
                
                totalComparisons++;
                if (arr[i].value <= arr[pivotIdx].value) {
                    arr[i].state = 0;
                    i++;
                    leftPointer = i;
                } else {
                    break;
                }
            }
            
            if (i < j) {
                arr[i].state = 4;
                arr[j].state = 4;
                sprintf(currentStep, "Moving element from position %d to position %d", i, j);
                DrawArrayVisualization(arr);
                WaitForNextStep();
                
                arr[j] = arr[i];
                arr[j].currentIndex = j;
                arr[j].state = 0;
                
                j--;
                rightPointer = j;
            }
        }
        
        // Place pivot in correct position
        arr[i] = arr[pivotIdx];
        arr[i].currentIndex = i;
        arr[i].state = 5;
        arr[i].isHighlighted = true;
        
        sprintf(currentStep, "Pivot placed at final position %d", i);
        DrawArrayVisualization(arr);
        WaitForNextStep();
        
        // Push sub-arrays to stack
        sortStack.push({i + 1, high});
        sortStack.push({low, i - 1});
        
        leftPointer = -1;
        rightPointer = -1;
    }
    
    // Mark all as sorted
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i].state = 5;
        arr[i].isHighlighted = true;
    }
    
    totalTime = GetTickCount() - startTime;
    sprintf(currentStep, "SORTING COMPLETE!");
    DrawArrayVisualization(arr);
}

// ======================================================
// Main Function
// ======================================================
int main() {
    system("title Quick Sort Visualizer");
    system("color 0A");
    
    cout << "==========================================" << endl;
    cout << "    ENHANCED QUICK SORT VISUALIZER" << endl;
    cout << "==========================================" << endl;
    cout << "\nEnter " << ARRAY_SIZE << " integers:" << endl;
    
    // Get input
    Element elements[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        cout << "Element [" << i << "]: ";
        int value;
        cin >> value;
        elements[i] = Element(value, i);
    }
    
    // Display input array
    cout << "\nYour array: ";
    for (int i = 0; i < ARRAY_SIZE; i++) {
        cout << elements[i].value;
        if (i < ARRAY_SIZE - 1) cout << ", ";
    }
    cout << "\n\nStarting visualization..." << endl;
    Sleep(2000);
    
    // Initialize graphics
    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT, EX_SHOWCONSOLE);
    
    if (GetHWnd() == NULL) {
        cerr << "Error: Cannot create graphics window!" << endl;
        system("pause");
        return -1;
    }
    
    SetWindowTextA(GetHWnd(), "Enhanced Quick Sort Visualizer");
    
    // Main loop
    while (true) {
        // Reset for new sort
        for (int i = 0; i < ARRAY_SIZE; i++) {
            elements[i].state = 0;
            elements[i].isHighlighted = false;
            elements[i].currentIndex = i;
        }
        
        sprintf(currentStep, "Ready to start - Press any key to begin");
        DrawArrayVisualization(elements);
        
        // Wait for start
        getmessage(EX_CHAR);
        
        // Perform sort
        isPaused = false;
        stepByStep = false;
        animationSpeed = 1;
        VisualizeQuickSort(elements);
        
        // Show completion and wait for restart
        drawText(WINDOW_WIDTH/2 - textwidth("SORTING COMPLETE!")/2, 
                 WINDOW_HEIGHT/2 + 100, 
                 "SORTING COMPLETE!", LIGHTGREEN);
                  
        drawText(WINDOW_WIDTH/2 - textwidth("Press R to restart or ESC to exit")/2,
                 WINDOW_HEIGHT - 60,
                 "Press R to restart or ESC to exit", LIGHTRED);
        
        // Wait for restart or exit
        while (true) {
            if (kbhit()) {
                int key = getch();
                if (key == 'r' || key == 'R') {
                    break;
                }
                if (key == 27) {
                    closegraph();
                    return 0;
                }
            }
            Sleep(50);
        }
    }
    
    closegraph();
    return 0;
}