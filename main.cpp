
#include <iostream>
#include <string>
#include <cctype>
using namespace std;


// ==========================================
// 1. ASSET CLASS
// ==========================================

class Asset {
public:
    int id;
    string name;
    string type;
    string owner;

    void displayAsset() {
        cout << "\nAsset ID: " << id;
        cout << "\nName: " << name;
        cout << "\nType: " << type;
        cout << "\nOwner: " << owner << endl;
    }
};


// ==========================================
// 2. KEYWORD MATCHING FUNCTIONS
// ==========================================

// Convert text into lowercase

string makeLower(string text) {
    for (int i = 0; i < text.length(); i++) {
        text[i] = tolower((unsigned char)text[i]);
    }

    return text;
}


// Check whether a phrase exists in text

bool containsKeyword(string text, string keyword) {
    return text.find(keyword) != string::npos;
}


// Check whether a matching phrase is negated

bool isNegated(string text, int position) {
    int start = position - 15;

    if (start < 0) {
        start = 0;
    }

    string before = text.substr(start, position - start);

    if (before.find("not ") != string::npos ||
        before.find("never ") != string::npos ||
        before.find("no longer ") != string::npos) {
        return true;
    }

    return false;
}


// Check a group of keywords

bool checkKeywords(string text, string words[],
                   int size, string& matched) {

    for (int i = 0; i < size; i++) {

        size_t position = text.find(words[i]);

        if (position != string::npos) {

            if (!isNegated(text, (int)position)) {
                matched = words[i];
                return true;
            }
        }
    }

    return false;
}


// ==========================================
// 3. AUTOMATIC RISK IDENTIFICATION
// ==========================================

bool identifyRisk(string description,
                  string& level,
                  string& matched,
                  string& reason,
                  int& priority) {

    string text = makeLower(description);

    // CRITICAL RISK KEYWORDS

    string criticalWords[] = {
        "data breach",
        "data stolen",
        "stolen data",
        "ransomware",
        "unauthorized access",
        "exposed database",
        "account compromised",
        "no backup",
        "missing backup",
        "without backup"
    };

    if (checkKeywords(text, criticalWords, 10, matched)) {

        level = "Critical";
        priority = 4;

        reason = "This issue may seriously affect sensitive data or system availability.";

        return true;
    }


    // HIGH RISK KEYWORDS

    string highWords[] = {
        "weak password",
        "weak passwords",
        "outdated software",
        "unpatched software",
        "malware",
        "virus infection",
        "default password",
        "no antivirus",
        "security update missing"
    };

    if (checkKeywords(text, highWords, 9, matched)) {

        level = "High";
        priority = 3;

        reason = "This issue may create a significant security weakness.";

        return true;
    }


    // MEDIUM RISK KEYWORDS

    string mediumWords[] = {
        "suspicious login",
        "failed login",
        "slow network",
        "frequent disconnection",
        "low storage",
        "system warning",
        "repeated login attempts"
    };

    if (checkKeywords(text, mediumWords, 7, matched)) {

        level = "Medium";
        priority = 2;

        reason = "This issue may affect normal system operation or require investigation.";

        return true;
    }


    // LOW RISK KEYWORDS

    string lowWords[] = {
        "minor issue",
        "temporary issue",
        "cosmetic problem",
        "non critical issue"
    };

    if (checkKeywords(text, lowWords, 4, matched)) {

        level = "Low";
        priority = 1;

        reason = "This description matches a predefined minor issue.";

        return true;
    }


    // UNKNOWN OR UNCLEAR ISSUE

    level = "Needs Review";
    matched = "No reliable keyword match";

    reason = "The system could not confidently classify this issue. Manual review is required.";

    priority = 0;

    return false;
}


// ==========================================
// 4. RISK CLASS
// ==========================================

class Risk {
private:
    int id;
    int assetId;

    string description;
    string level;
    string matchedKeyword;
    string reason;

    int priority;

public:

    Risk() {
        id = 0;
        assetId = 0;
        priority = 0;
    }

    void setRisk(int riskId, int aId, string desc) {

        id = riskId;
        assetId = aId;
        description = desc;

        identifyRisk(description, level,
                     matchedKeyword, reason, priority);
    }

    int getId() {
        return id;
    }

    int getPriority() {
        return priority;
    }

    void displayRisk() {

        cout << "\n-----------------------------";

        cout << "\nRisk ID: " << id;
        cout << "\nAsset ID: " << assetId;
        cout << "\nIssue: " << description;
        cout << "\nMatched Keyword: " << matchedKeyword;
        cout << "\nRisk Level: " << level;
        cout << "\nReason: " << reason;

        cout << "\n-----------------------------" << endl;
    }
};


// ==========================================
// 5. LINKED LIST - RISK STORAGE
// ==========================================

class Node {
public:
    Risk data;
    Node* next;
};

class RiskList {
private:
    Node* head;

public:

    RiskList() {
        head = NULL;
    }

    ~RiskList() {

        Node* current = head;

        while (current != NULL) {

            Node* temp = current;
            current = current->next;

            delete temp;
        }
    }


    // Insert risk at beginning

    void addRisk(Risk r) {

        Node* newNode = new Node;

        newNode->data = r;
        newNode->next = head;

        head = newNode;

        cout << "\nRisk added successfully!" << endl;
    }


    // Display all risks

    void displayRisks() {

        if (head == NULL) {
            cout << "\nNo risks available." << endl;
            return;
        }

        Node* current = head;

        while (current != NULL) {

            current->data.displayRisk();
            current = current->next;
        }
    }


    // Linear search

    Risk* searchRisk(int id) {

        Node* current = head;

        while (current != NULL) {

            if (current->data.getId() == id) {
                return &current->data;
            }

            current = current->next;
        }

        return NULL;
    }


    // Delete risk

    bool deleteRisk(int id, Risk& deletedRisk) {

        Node* current = head;
        Node* previous = NULL;

        while (current != NULL) {

            if (current->data.getId() == id) {

                deletedRisk = current->data;

                if (previous == NULL) {
                    head = current->next;
                }
                else {
                    previous->next = current->next;
                }

                delete current;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }


    // Bubble sort by risk priority

    void sortRisks() {

        if (head == NULL || head->next == NULL) {
            cout << "\nNot enough risks to sort." << endl;
            return;
        }

        bool swapped;

        do {

            swapped = false;

            Node* current = head;

            while (current->next != NULL) {

                if (current->data.getPriority() <
                    current->next->data.getPriority()) {

                    Risk temp = current->data;

                    current->data = current->next->data;
                    current->next->data = temp;

                    swapped = true;
                }

                current = current->next;
            }

        } while (swapped);

        cout << "\nRisks sorted successfully!" << endl;
    }
};


// ==========================================
// 6. STACK - UNDO DELETION
// ==========================================

class UndoStack {
private:
    Risk items[50];
    int top;

public:

    UndoStack() {
        top = -1;
    }

    bool push(Risk r) {

        if (top == 49) {
            return false;
        }

        top++;
        items[top] = r;

        return true;
    }

    bool pop(Risk& r) {

        if (top == -1) {
            return false;
        }

        r = items[top];
        top--;

        return true;
    }
};


// ==========================================
// 7. QUEUE - PENDING ASSESSMENTS
// ==========================================

class AssessmentQueue {
private:
    int items[50];

    int front;
    int rear;
    int count;

public:

    AssessmentQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool enqueue(int id) {

        if (count == 50) {
            return false;
        }

        rear = (rear + 1) % 50;

        items[rear] = id;
        count++;

        return true;
    }

    bool dequeue(int& id) {

        if (count == 0) {
            return false;
        }

        id = items[front];

        front = (front + 1) % 50;

        count--;

        return true;
    }
};


// ==========================================
// 8. GRAPH - ASSET DEPENDENCIES
// ==========================================

class AssetGraph {
private:
    int edges[5][5];

public:

    AssetGraph() {

        for (int i = 0; i < 5; i++) {

            for (int j = 0; j < 5; j++) {
                edges[i][j] = 0;
            }
        }
    }

    void addConnection(int a, int b) {

        edges[a][b] = 1;
        edges[b][a] = 1;
    }

    void displayGraph(Asset assets[]) {

        cout << "\nASSET DEPENDENCIES\n";

        for (int i = 0; i < 5; i++) {

            for (int j = i + 1; j < 5; j++) {

                if (edges[i][j] == 1) {

                    cout << assets[i].name << " <--> "
                         << assets[j].name << endl;
                }
            }
        }
    }
};


// ==========================================
// 9. MAIN FUNCTION
// ==========================================

int main() {

    // ASSET ARRAY

    Asset assets[5];

    assets[0].id = 1;
    assets[0].name = "University Database";
    assets[0].type = "Server";
    assets[0].owner = "IT Department";

    assets[1].id = 2;
    assets[1].name = "Library Management System";
    assets[1].type = "Software";
    assets[1].owner = "Library Department";

    assets[2].id = 3;
    assets[2].name = "Network Router";
    assets[2].type = "Network Device";
    assets[2].owner = "Network Department";

    assets[3].id = 4;
    assets[3].name = "Student Records";
    assets[3].type = "Database";
    assets[3].owner = "Admin Department";

    assets[4].id = 5;
    assets[4].name = "Computer Lab";
    assets[4].type = "Hardware";
    assets[4].owner = "IT Department";


    // CREATE DATA STRUCTURES

    RiskList riskList;
    UndoStack undoStack;
    AssessmentQueue assessmentQueue;
    AssetGraph graph;

    int nextRiskId = 1;
    int choice;


    // GRAPH CONNECTIONS

    graph.addConnection(0, 2);
    graph.addConnection(0, 3);
    graph.addConnection(1, 3);
    graph.addConnection(2, 4);


    // MAIN MENU

    do {

        cout << "\n\n========== CYBERSHIELD ==========";

        cout << "\n1. Display All Assets";
        cout << "\n2. Report a Security Issue";
        cout << "\n3. Display All Risks";
        cout << "\n4. Search Risk";
        cout << "\n5. Sort Risks";
        cout << "\n6. Delete Risk";
        cout << "\n7. Undo Deletion";
        cout << "\n8. Add Assessment to Queue";
        cout << "\n9. Process Assessment";
        cout << "\n10. Display Asset Dependencies";
        cout << "\n11. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;


        // OPTION 1: DISPLAY ASSETS

        if (choice == 1) {

            for (int i = 0; i < 5; i++) {
                assets[i].displayAsset();
            }
        }


        // OPTION 2: REPORT SECURITY ISSUE

        else if (choice == 2) {

            int assetId;
            string description;

            cout << "\nEnter Asset ID (1-5): ";
            cin >> assetId;

            if (assetId < 1 || assetId > 5) {

                cout << "Invalid Asset ID." << endl;
                continue;
            }

            cout << "\nDescribe the security issue: ";

            getline(cin >> ws, description);

            Risk r;

            r.setRisk(nextRiskId, assetId, description);

            cout << "\nAUTOMATIC RISK ANALYSIS";

            r.displayRisk();

            riskList.addRisk(r);

            nextRiskId++;
        }


        // OPTION 3: DISPLAY ALL RISKS

        else if (choice == 3) {
            riskList.displayRisks();
        }


        // OPTION 4: SEARCH RISK

        else if (choice == 4) {

            int id;

            cout << "Enter Risk ID: ";
            cin >> id;

            Risk* result = riskList.searchRisk(id);

            if (result != NULL) {

                cout << "\nRisk Found!";
                result->displayRisk();
            }
            else {
                cout << "\nRisk not found." << endl;
            }
        }


        // OPTION 5: SORT RISKS

        else if (choice == 5) {

            riskList.sortRisks();
            riskList.displayRisks();
        }


        // OPTION 6: DELETE RISK

        else if (choice == 6) {

            int id;

            cout << "Enter Risk ID to delete: ";
            cin >> id;

            Risk* found = riskList.searchRisk(id);

            if (found == NULL) {
                cout << "Risk not found." << endl;
            }
            else {

                Risk deletedRisk = *found;

                if (undoStack.push(deletedRisk)) {

                    Risk removedRisk;

                    if (riskList.deleteRisk(id, removedRisk)) {
                        cout << "Risk deleted successfully." << endl;
                    }
                }
                else {
                    cout << "Undo stack is full. Risk not deleted." << endl;
                }
            }
        }


        // OPTION 7: UNDO DELETION

        else if (choice == 7) {

            Risk restoredRisk;

            if (undoStack.pop(restoredRisk)) {

                riskList.addRisk(restoredRisk);

                cout << "Last deleted risk restored." << endl;
            }
            else {
                cout << "Nothing to undo." << endl;
            }
        }


        // OPTION 8: ADD ASSESSMENT

        else if (choice == 8) {

            int id;

            cout << "Enter Risk ID: ";
            cin >> id;

            if (riskList.searchRisk(id) != NULL) {

                if (assessmentQueue.enqueue(id)) {
                    cout << "Assessment added to queue." << endl;
                }
                else {
                    cout << "Queue is full." << endl;
                }
            }
            else {
                cout << "Risk not found." << endl;
            }
        }


        // OPTION 9: PROCESS ASSESSMENT

        else if (choice == 9) {

            int id;

            if (assessmentQueue.dequeue(id)) {

                cout << "\nProcessing Risk ID: " << id << endl;

                Risk* result = riskList.searchRisk(id);

                if (result != NULL) {
                    result->displayRisk();
                }
                else {
                    cout << "This risk has been deleted." << endl;
                }
            }
            else {
                cout << "No pending assessments." << endl;
            }
        }


        // OPTION 10: DISPLAY GRAPH

        else if (choice == 10) {
            graph.displayGraph(assets);
        }


        // OPTION 11: EXIT

        else if (choice == 11) {
            cout << "\nThank you for using CyberShield!" << endl;
        }


        else {
            cout << "\nInvalid choice." << endl;
        }

    } while (choice != 11);


    return 0;
}
