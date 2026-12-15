#include <iostream>
#include <string>

using namespace std;

// 1. Structure for the subject area (Variant 6)
struct Smartphone {
    string model;      // smartphone model
    int memoryGB;      // memory in GB
    double screenSize; // screen diagonal in inches
    bool has5G;        // 5G support
};

// Singly linked list node structure
struct Node {
    Smartphone data;
    Node* next;
};

// 2. Add an element to the beginning of the list
void pushFront(Node*& head, const Smartphone& phone) {
    Node* newNode = new Node;
    newNode->data = phone;
    newNode->next = head;
    head = newNode;
}

// Print the entire list to the console
void printList(const Node* head) {
    if (head == nullptr) {
        cout << "The list is empty." << endl;
        return;
    }

    const Node* current = head;
    int index = 1;
    while (current != nullptr) {
        cout << index++ << ". Model: " << current->data.model
             << " | Memory: " << current->data.memoryGB << " GB"
             << " | Screen: " << current->data.screenSize << "\""
             << " | 5G: " << (current->data.has5G ? "Yes" : "No") << endl;
        current = current->next;
    }
}

// Individual task: find the smartphone with maximum memory among 5G models
void findMaxMemory5G(const Node* head) {
    const Node* current = head;
    const Node* bestPhone = nullptr;

    while (current != nullptr) {
        if (current->data.has5G) {
            if (bestPhone == nullptr || current->data.memoryGB > bestPhone->data.memoryGB) {
                bestPhone = current;
            }
        }
        current = current->next;
    }

    cout << "\n--- Individual Task Result ---" << endl;
    if (bestPhone != nullptr) {
        cout << "Smartphone with max memory and 5G support: "
             << bestPhone->data.model << " (" << bestPhone->data.memoryGB << " GB, "
             << "screen " << bestPhone->data.screenSize << "\")" << endl;
    } else {
        cout << "No smartphones with 5G support found in the list." << endl;
    }
}

// Free dynamic memory
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// 3. Main function
int main() {
    Node* head = nullptr; // Initially the list is empty

    // Populate the list with 5 test elements
    pushFront(head, {"iPhone 15 Pro", 256, 6.1, true});
    pushFront(head, {"Samsung Galaxy S24 Ultra", 512, 6.8, true});
    pushFront(head, {"Redmi Note 12", 128, 6.67, false});
    pushFront(head, {"Google Pixel 8", 128, 6.2, true});
    pushFront(head, {"Realme C55", 256, 6.72, false}); // 256 GB, but no 5G

    cout << "=== Smartphone List ===" << endl;
    printList(head);

    // Execute the individual task
    findMaxMemory5G(head);

    // Free allocated memory
    deleteList(head);

    return 0;
}

