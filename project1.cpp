#include <iostream>
using namespace std;

// Global variables and structures
struct ListNode {
    int pidx;
    ListNode *next;
};

struct ProcessBlock {
    int creator;
    ListNode *childList;
};

ProcessBlock *table = NULL;
int maxProcs = 0;

/* void functions */
void showHierarchy() {
    for (int k = 0; k < maxProcs; k++) {
        if (table[k].creator != -1 && table[k].childList != NULL) {
            cout << "PCB[" << k << "] is the parent of ";
            ListNode *temp = table[k].childList;
            while (temp != NULL) {
                cout << " PCB[" << temp->pidx << "]";
                temp = temp->next;
            }
            cout << '\n';
        }
    }
}

void setupParameters() {
    cout << "Enter maximum number of processes: ";
    cin >> maxProcs;

    table = new ProcessBlock[maxProcs];

    table[0].creator = 0;
    table[0].childList = NULL;

    for (int k = 1; k < maxProcs; k++) {
        table[k].creator = -1;
        table[k].childList = NULL;
    }

    return;
}

void addChild() {
    int par;
    int avail;

    cout << "Enter the parent process index: ";
    cin >> par;

    avail = 1;
    while (avail < maxProcs && table[avail].creator != -1) {
        avail++;
    }

    table[avail].creator = par;
    table[avail].childList = NULL;

    ListNode *fresh = new ListNode;
    fresh->pidx = avail;
    fresh->next = NULL;

    if (table[par].childList == NULL) {
        table[par].childList = fresh;
    } else {
        ListNode *temp = table[par].childList;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = fresh;
    }

    showHierarchy();
    return;
}

void removeDescendants(ListNode *nd) {
    if (nd == NULL) {
        return;
    }

    removeDescendants(nd->next);

    int idx = nd->pidx;

    removeDescendants(table[idx].childList);
    table[idx].childList = NULL;

    delete nd;
    table[idx].creator = -1;

    return;
}

void destroyChildren() {
    int target;

    cout << "Enter the index of the process whose descendants are to be destroyed: ";
    cin >> target;

    removeDescendants(table[target].childList);
    table[target].childList = NULL;

    showHierarchy();
    return;
}

void cleanup() {
    if (table != NULL) {
        if (table[0].childList != NULL) {
            removeDescendants(table[0].childList);
            table[0].childList = NULL;
        }
        delete[] table;
        table = NULL;
    }
    return;
}

int main() {
    int sel = 0;

    while(sel != 4) {
        cout << '\n';
        cout << "Process creation and destruction" << '\n';
        cout << "================================" << '\n';
        cout << "1) Enter parameters" << '\n';
        cout << "2) Create a new child process" << '\n';
        cout << "3) Destroy all descendants of a process" << '\n';
        cout << "4) Quit program and free memory" << '\n';
        cout << '\n';
        cout << "Enter selection: ";
        cin >> sel;

        if(sel == 1) {
            setupParameters();
        } else if (sel == 2) {
            addChild();
        } else if (sel == 3) {
            destroyChildren();
        } else if (sel == 4) {
            cout << "Quitting program..." << '\n';
            cleanup();
        }
    }

    return 1;
}

/*
ian@Julians-MacBook-Pro-9 Project 1 % ./project1

Process creation and destruction
================================
1) Enter parameters
2) Create a new child process
3) Destroy all descendants of a process
4) Quit program and free memory

Enter selection: 1
Enter maximum number of processes: 5

Process creation and destruction
================================
1) Enter parameters
2) Create a new child process
3) Destroy all descendants of a process
4) Quit program and free memory

Enter selection: 2
Enter the parent process index: 0
PCB[0] is the parent of  PCB[1]

Process creation and destruction
================================
1) Enter parameters
2) Create a new child process
3) Destroy all descendants of a process
4) Quit program and free memory

Enter selection: 2
Enter the parent process index: 0
PCB[0] is the parent of  PCB[1] PCB[2]

Process creation and destruction
================================
1) Enter parameters
2) Create a new child process
3) Destroy all descendants of a process
4) Quit program and free memory

Enter selection: 2
Enter the parent process index: 2
PCB[0] is the parent of  PCB[1] PCB[2]
PCB[2] is the parent of  PCB[3]

Process creation and destruction
================================
1) Enter parameters
2) Create a new child process
3) Destroy all descendants of a process
4) Quit program and free memory

Enter selection: 2
Enter the parent process index: 0
PCB[0] is the parent of  PCB[1] PCB[2] PCB[4]
PCB[2] is the parent of  PCB[3]

Process creation and destruction
================================
1) Enter parameters
2) Create a new child process
3) Destroy all descendants of a process
4) Quit program and free memory

Enter selection: 3
Enter the index of the process whose descendants are to be destroyed: 0

Process creation and destruction
================================
1) Enter parameters
2) Create a new child process
3) Destroy all descendants of a process
4) Quit program and free memory

Enter selection: 4
Quitting program...
*/