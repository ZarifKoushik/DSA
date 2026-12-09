#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

//Linked List Creation from Array

Node* createLinkedListFromArray(int arr[], int size) {
    if (size == 0) return nullptr;

    Node* head = new Node(arr[0]);
    Node* current = head;

    for (int i = 1; i < size; i++) {
        current->next = new Node(arr[i]);
        current = current->next;
    }

    return head;
}

//Linked List Traversal

void traverseLinkedList(Node* head)
{
    Node* current=head;
    while(current!=nullptr)
    {
        cout<<current->data<<" ";
        current=current->next;
    }
}

void printLinkedListBeforeOrAfter(Node* head, const char* state) {
    cout << state << ": ";
    if (head == nullptr) {
        cout << "(empty)";
    } else {
        traverseLinkedList(head);
    }
    cout << endl;
}

//Finding Index of an Element(value) in Linked List

int findIndexOfElement(Node* head, int value) {
    Node* current = head;
    int index = 0;

    while (current != nullptr) {
        if (current->data == value) {
            return index;
        }
        current = current->next;
        index++;
    }

    return -1; // Element not found
}

//Finding value of an Element at a given Index in Linked List

int findValueAtIndex(Node* head, int index) {
    Node* current = head;
    int currentIndex = 0;

    while (current != nullptr) {
        if (currentIndex == index) {
            return current->data;
        }
        current = current->next;
        currentIndex++;
    }

    return -1; // Index out of bounds
}

//Getting Node at a given Index in Linked List

Node* getNodeAtIndex(Node* head, int index) {
    Node* current = head;
    int currentIndex = 0;

    while (current != nullptr) {
        if (currentIndex == index) {
            return current;
        }
        current = current->next;
        currentIndex++;
    }

    return nullptr; // Index out of bounds
}

//Inserting a Node at the Beginning of Linked List

Node *insertAtBeginning(Node* head, int value) {
    Node* newNode = new Node(value);
    newNode->next = head;
    return newNode; // New head of the list
}

//Inserting a node at any given Index in Linked List

Node* insertAtIndex(Node* head, int index, int value) {
    if (index == 0) {
        return insertAtBeginning(head, value);
    }

    Node* current = head;
    int currentIndex = 0;

    while (current != nullptr && currentIndex < index - 1) {
        current = current->next;
        currentIndex++;
    }

    if (current == nullptr) {
        cout << "Index out of bounds" << endl;
        return head; // Return original head if index is out of bounds
    }

    Node* newNode = new Node(value);
    newNode->next = current->next;
    current->next = newNode;

    return head; // Return original head
}

/*
    Inserting a Node at a given Index in Linked List
    Node* insertAtIndex(Node* head, int index, int value)
    {
        Node* prevNode = getNodeAtIndex(head, index - 1);
        if(prevNode != nullptr)
        {
            Node* newNode = new Node(value);
            newNode->next = prevNode->next;
            prevNode->next = newNode;
        }
        else
        {
            cout << "Index out of bounds" << endl;
        }
    }
*/

// Inserting a Node at the End of Linked List

Node* insertAtEnd(Node* head, int value) {
    Node* newNode = new Node(value);
    if (head == nullptr) {
        return newNode; // New head of the list
    }

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;

    return head; // Return original head
}

// Removing Head Node from Linked List
Node* removeHead(Node* head) {
    if (head == nullptr) {
        return nullptr; // List is empty
    }

    Node* newHead = head->next;
    delete head; // Free memory of the old head
    return newHead; // Return new head of the list
}

// Removing Tail Node from Linked List
Node* removeTail(Node* head) {
    if (head == nullptr) {
        return nullptr; // List is empty
    }

    if (head->next == nullptr) {
        delete head; // Free memory of the only node
        return nullptr; // List becomes empty
    }

    Node* current = head;
    while (current->next->next != nullptr) {
        current = current->next;
    }

    delete current->next; // Free memory of the tail node
    current->next = nullptr; // Update the second last node's next to nullptr

    return head; // Return original head
}

// Removing a Node at a given Index in Linked List
Node* removeAtIndex(Node* head, int index) {
    if (index == 0) {
        return removeHead(head);
    }

    Node* current = head;
    int currentIndex = 0;

    while (current != nullptr && currentIndex < index - 1) {
        current = current->next;
        currentIndex++;
    }

    if (current == nullptr || current->next == nullptr) {
        cout << "Index out of bounds" << endl;
        return head; // Return original head if index is out of bounds
    }

    Node* nodeToRemove = current->next;
    current->next = current->next->next;
    delete nodeToRemove; // Free memory of the node to be removed

    return head; // Return original head
}

//Update Elemnet value at a given Index in Linked List
Node* updateValueAtIndex(Node* head, int index, int value) {
    Node* current = head;
    int currentIndex = 0;

    while (current != nullptr) {
        if (currentIndex == index) {
            current->data = value; // Update the value
            return head; // Return original head
        }
        current = current->next;
        currentIndex++;
    }

    cout << "Index out of bounds" << endl;
    return head; // Return original head if index is out of bounds
}

// Left Rotate by  k Nodes in Linked List

Node* leftRotateByK(Node* head, int k) {
    if (head == nullptr || k <= 0) {
        return head; // No rotation needed
    }

    Node* current = head;
    int length = 1;

    // Find the length of the linked list
    while (current->next != nullptr) {
        current = current->next;
        length++;
    }

    // If k is greater than or equal to the length, adjust k
    k = k % length;
    if (k == 0) {
        return head; // No rotation needed
    }

    // Find the new head after rotation
    current = head;
    for (int i = 1; i < k; i++) {
        current = current->next;
    }

    Node* newHead = current->next;
    current->next = nullptr; // Break the link

    // Connect the end of the original list to the old head
    Node* tail = newHead;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    tail->next = head;

    return newHead; // Return new head after rotation
}

// Right Rotate by k Nodes in Linked List
Node* rightRotateByK(Node* head, int k) {
    if (head == nullptr || k <= 0) {
        return head; // No rotation needed
    }

    Node* current = head;
    int length = 1;

    // Find the length of the linked list
    while (current->next != nullptr) {
        current = current->next;
        length++;
    }

    // If k is greater than or equal to the length, adjust k
    k = k % length;
    if (k == 0) {
        return head; // No rotation needed
    }

    // Find the new head after rotation
    current = head;
    for (int i = 1; i < length - k; i++) {
        current = current->next;
    }

    Node* newHead = current->next;
    current->next = nullptr; // Break the link

    // Connect the end of the original list to the old head
    Node* tail = newHead;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    tail->next = head;

    return newHead; // Return new head after rotation
}

// Reverse a Linked List using Iterative Method
Node* reverseLinkedListIterative(Node* head) {
    Node* prev = nullptr;
    Node* current = head;
    Node* next = nullptr;

    while (current != nullptr) {
        next = current->next; // Store next node
        current->next = prev; // Reverse the link
        prev = current;       // Move prev to current
        current = next;       // Move to next node
    }

    return prev; // New head of the reversed list
}

// Reverse a Linked List using Recursive Method
Node* reverseLinkedListRecursive(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        return head; // Base case: empty list or single node
    }

    Node* newHead = reverseLinkedListRecursive(head->next); // Reverse the rest of the list
    head->next->next = head; // Make the next node point to the current node
    head->next = nullptr; // Set the current node's next to nullptr

    return newHead; // Return new head of the reversed list
}

// Menu for Linked List Operations
void printMenu() {
    cout << "Linked List Operations Menu:" << endl;
    cout << "1. Create Linked List from Array" << endl;
    cout << "2. Traverse Linked List" << endl;
    cout << "3. Find Index of an Element" << endl;
    cout << "4. Find Value at a Given Index" << endl;
    cout << "5. Get Node at a Given Index" << endl;
    cout << "6. Insert Node at Beginning" << endl;
    cout << "7. Insert Node at a Given Index" << endl;
    cout << "8. Insert Node at End" << endl;
    cout << "9. Remove Head Node" << endl;
    cout << "10. Remove Tail Node" << endl;
    cout << "11. Remove Node at a Given Index" << endl;
    cout << "12. Update Value at a Given Index" << endl;
    cout << "13. Left Rotate by k Nodes" << endl;
    cout << "14. Right Rotate by k Nodes" << endl;
    cout << "15. Reverse Linked List (Iterative)" << endl;
    cout << "16. Reverse Linked List (Recursive)" << endl;
    cout << "17. Show Code for Operations" << endl;
    cout << "0. Exit" << endl;
}

// Returns the source code of the chosen operation as text
const char* getOperationCode(int choice) {
    switch (choice) {
        case 1: return R"CODE(
Node* createLinkedListFromArray(int arr[], int size) {
    if (size == 0) return nullptr;

    Node* head = new Node(arr[0]);
    Node* current = head;

    for (int i = 1; i < size; i++) {
        current->next = new Node(arr[i]);
        current = current->next;
    }
    return head;
}
)CODE";

        case 2: return R"CODE(
void traverseLinkedList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
}
)CODE";

        case 3: return R"CODE(
int findIndexOfElement(Node* head, int value) {
    Node* current = head;
    int index = 0;
    while (current != nullptr) {
        if (current->data == value) return index;
        current = current->next;
        index++;
    }
    return -1; // Element not found
}
)CODE";

        case 4: return R"CODE(
int findValueAtIndex(Node* head, int index) {
    Node* current = head;
    int currentIndex = 0;
    while (current != nullptr) {
        if (currentIndex == index) return current->data;
        current = current->next;
        currentIndex++;
    }
    return -1; // Index out of bounds
}
)CODE";

        case 5: return R"CODE(
Node* getNodeAtIndex(Node* head, int index) {
    Node* current = head;
    int currentIndex = 0;
    while (current != nullptr) {
        if (currentIndex == index) return current;
        current = current->next;
        currentIndex++;
    }
    return nullptr; // Index out of bounds
}
)CODE";

        case 6: return R"CODE(
Node* insertAtBeginning(Node* head, int value) {
    Node* newNode = new Node(value);
    newNode->next = head;
    return newNode; // New head
}
)CODE";

        case 7: return R"CODE(
Node* insertAtIndex(Node* head, int index, int value) {
    if (index == 0) return insertAtBeginning(head, value);

    Node* current = head;
    int currentIndex = 0;
    while (current != nullptr && currentIndex < index - 1) {
        current = current->next;
        currentIndex++;
    }
    if (current == nullptr) {
        cout << "Index out of bounds" << endl;
        return head;
    }
    Node* newNode = new Node(value);
    newNode->next = current->next;
    current->next = newNode;
    return head;
}
)CODE";

        case 8: return R"CODE(
Node* insertAtEnd(Node* head, int value) {
    Node* newNode = new Node(value);
    if (head == nullptr) return newNode;

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
    return head;
}
)CODE";

        case 9: return R"CODE(
Node* removeHead(Node* head) {
    if (head == nullptr) return nullptr;
    Node* newHead = head->next;
    delete head;
    return newHead;
}
)CODE";

        case 10: return R"CODE(
Node* removeTail(Node* head) {
    if (head == nullptr) return nullptr;
    if (head->next == nullptr) {
        delete head;
        return nullptr;
    }
    Node* current = head;
    while (current->next->next != nullptr) {
        current = current->next;
    }
    delete current->next;
    current->next = nullptr;
    return head;
}
)CODE";

        case 11: return R"CODE(
Node* removeAtIndex(Node* head, int index) {
    if (index == 0) return removeHead(head);

    Node* current = head;
    int currentIndex = 0;
    while (current != nullptr && currentIndex < index - 1) {
        current = current->next;
        currentIndex++;
    }
    if (current == nullptr || current->next == nullptr) {
        cout << "Index out of bounds" << endl;
        return head;
    }
    Node* nodeToRemove = current->next;
    current->next = current->next->next;
    delete nodeToRemove;
    return head;
}
)CODE";

        case 12: return R"CODE(
Node* updateValueAtIndex(Node* head, int index, int value) {
    Node* current = head;
    int currentIndex = 0;
    while (current != nullptr) {
        if (currentIndex == index) {
            current->data = value;
            return head;
        }
        current = current->next;
        currentIndex++;
    }
    cout << "Index out of bounds" << endl;
    return head;
}
)CODE";

        case 13: return R"CODE(
Node* leftRotateByK(Node* head, int k) {
    if (head == nullptr || k <= 0) return head;

    Node* current = head;
    int length = 1;
    while (current->next != nullptr) {
        current = current->next;
        length++;
    }
    k = k % length;
    if (k == 0) return head;

    current = head;
    for (int i = 1; i < k; i++) {
        current = current->next;
    }
    Node* newHead = current->next;
    current->next = nullptr;

    Node* tail = newHead;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    tail->next = head;
    return newHead;
}
)CODE";

        case 14: return R"CODE(
Node* rightRotateByK(Node* head, int k) {
    if (head == nullptr || k <= 0) return head;

    Node* current = head;
    int length = 1;
    while (current->next != nullptr) {
        current = current->next;
        length++;
    }
    k = k % length;
    if (k == 0) return head;

    current = head;
    for (int i = 1; i < length - k; i++) {
        current = current->next;
    }
    Node* newHead = current->next;
    current->next = nullptr;

    Node* tail = newHead;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    tail->next = head;
    return newHead;
}
)CODE";

        case 15: return R"CODE(
Node* reverseLinkedListIterative(Node* head) {
    Node* prev = nullptr;
    Node* current = head;
    Node* next = nullptr;
    while (current != nullptr) {
        next = current->next;   // Store next node
        current->next = prev;   // Reverse the link
        prev = current;         // Move prev forward
        current = next;         // Move current forward
    }
    return prev; // New head
}
)CODE";

        case 16: return R"CODE(
Node* reverseLinkedListRecursive(Node* head) {
    if (head == nullptr || head->next == nullptr) return head;

    Node* newHead = reverseLinkedListRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;
    return newHead;
}
)CODE";

        default: return nullptr;
    }
}

// Menu that shows the code for each operation
void printMenuCode() {
    int codeChoice;
    do {
        cout << "\nLinked List Operations Menu Code:" << endl;
        cout << "1. Create Linked List from Array" << endl;
        cout << "2. Traverse Linked List" << endl;
        cout << "3. Find Index of an Element" << endl;
        cout << "4. Find Value at a Given Index" << endl;
        cout << "5. Get Node at a Given Index" << endl;
        cout << "6. Insert Node at Beginning" << endl;
        cout << "7. Insert Node at a Given Index" << endl;
        cout << "8. Insert Node at End" << endl;
        cout << "9. Remove Head Node" << endl;
        cout << "10. Remove Tail Node" << endl;
        cout << "11. Remove Node at a Given Index" << endl;
        cout << "12. Update Value at a Given Index" << endl;
        cout << "13. Left Rotate by k Nodes" << endl;
        cout << "14. Right Rotate by k Nodes" << endl;
        cout << "15. Reverse Linked List (Iterative)" << endl;
        cout << "16. Reverse Linked List (Recursive)" << endl;
        cout << "0. Back to main menu" << endl;
        cout << "Enter the operation number to see its code: ";
        cin >> codeChoice;

        if (codeChoice == 0) break;

        const char* code = getOperationCode(codeChoice);
        if (code != nullptr) {
            cout << code << endl;
        } else {
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (true);
}

int main() {
    Node* head = nullptr;
    int choice, value, index, k;

    do {
        printMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                printLinkedListBeforeOrAfter(head, "Before modification");
                int size;
                cout << "Enter the size of the array: ";
                cin >> size;
                int* arr = new int[size];
                cout << "Enter the elements of the array: ";
                for (int i = 0; i < size; i++) {
                    cin >> arr[i];
                }
                head = createLinkedListFromArray(arr, size);
                delete[] arr; // Free the allocated memory for the array
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            }
            case 2:
                traverseLinkedList(head);
                cout << endl;
                break;
            case 3:
                cout << "Enter the value to find its index: ";
                cin >> value;
                index = findIndexOfElement(head, value);
                if (index != -1) {
                    cout << "Index of " << value << " is: " << index << endl;
                } else {
                    cout << value << " not found in the list." << endl;
                }
                break;
            case 4:
                cout << "Enter the index to find its value: ";
                cin >> index;
                value = findValueAtIndex(head, index);
                if (value != -1) {
                    cout << "Value at index " << index << " is: " << value << endl;
                } else {
                    cout << "Index out of bounds." << endl;
                }
                break;
            case 5: {
                cout << "Enter the index to get the node: ";
                cin >> index;
                Node* node = getNodeAtIndex(head, index);
                if (node != nullptr) {
                    cout << "Node at index " << index << " has value: " << node->data << endl;
                } else {
                    cout << "Index out of bounds." << endl;
                }
                break;
            }
            case 6:
                printLinkedListBeforeOrAfter(head, "Before modification");
                cout << "Enter the value to insert at the beginning: ";
                cin >> value;
                head = insertAtBeginning(head, value);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 7:
                printLinkedListBeforeOrAfter(head, "Before modification");
                cout << "Enter the index and value to insert: ";
                cin >> index >> value;
                head = insertAtIndex(head, index, value);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;  
            case 8:
                printLinkedListBeforeOrAfter(head, "Before modification");
                cout << "Enter the value to insert at the end: ";
                cin >> value;
                head = insertAtEnd(head, value);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 9:
                printLinkedListBeforeOrAfter(head, "Before modification");
                head = removeHead(head);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 10:
                printLinkedListBeforeOrAfter(head, "Before modification");
                head = removeTail(head);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 11:
                printLinkedListBeforeOrAfter(head, "Before modification");
                cout << "Enter the index to remove the node: ";
                cin >> index;
                head = removeAtIndex(head, index);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 12:
                printLinkedListBeforeOrAfter(head, "Before modification");
                cout << "Enter the index and new value to update: ";
                cin >> index >> value;
                head = updateValueAtIndex(head, index, value);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 13:
                printLinkedListBeforeOrAfter(head, "Before modification");
                cout << "Enter the number of nodes to left rotate: ";
                cin >> k;
                head = leftRotateByK(head, k);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 14:
                printLinkedListBeforeOrAfter(head, "Before modification");
                cout << "Enter the number of nodes to right rotate: ";
                cin >> k;
                head = rightRotateByK(head, k);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 15:
                printLinkedListBeforeOrAfter(head, "Before modification");
                head = reverseLinkedListIterative(head);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 16:
                printLinkedListBeforeOrAfter(head, "Before modification");
                head = reverseLinkedListRecursive(head);
                printLinkedListBeforeOrAfter(head, "After modification");
                break;
            case 17:
                printMenuCode();
                break;
            case 0:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);

    while (head != nullptr) {
        head = removeHead(head);
    }

    return 0;
}
    
