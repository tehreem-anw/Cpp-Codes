#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

// Same recursive merge function for standard NULL-terminated lists
Node* mergeRecursive(Node* head1, Node* head2) {
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;

    if (head1->data <= head2->data) {
        head1->next = mergeRecursive(head1->next, head2);
        return head1;
    } 
    else {
        head2->next = mergeRecursive(head1, head2->next);
        return head2;
    }
}

// Wrapper function to handle circular linked lists
Node* mergeCircularLists(Node* head1, Node* head2) {
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;

    // 1. Find tails of both circular lists
    Node* tail1 = head1;
    while (tail1->next != head1) {
        tail1 = tail1->next;
    }

    Node* tail2 = head2;
    while (tail2->next != head2) {
        tail2 = tail2->next;
    }

    // 2. Break the circles so recursion knows where to stop
    tail1->next = NULL;
    tail2->next = NULL;

    // 3. Merge recursively
    Node* mergedHead = mergeRecursive(head1, head2);

    // 4. Reconnect the final tail back to mergedHead to make it circular again
    // (The new tail is whichever of tail1 or tail2 still points to NULL)
    Node* newTail = (tail1->next == NULL) ? tail1 : tail2;
    newTail->next = mergedHead;

    return mergedHead;
}

void printCircularList(Node* head) {
    if (head == NULL) return;

    Node* temp = head;
    do {
        cout << temp->data << " -> ";
        temp = temp->next;
    } while (temp != head);
    cout << "(back to " << head->data << ")" << endl;
}

int main() {
    // Circular List 1: 1 -> 3 -> 5 -> (back to 1)
    Node* head1 = new Node(1);
    head1->next = new Node(3);
    head1->next->next = new Node(5);
    head1->next->next->next = head1;

    // Circular List 2: 2 -> 4 -> 6 -> (back to 2)
    Node* head2 = new Node(2);
    head2->next = new Node(4);
    head2->next->next = new Node(6);
    head2->next->next->next = head2;

    Node* mergedHead = mergeCircularLists(head1, head2);
    printCircularList(mergedHead);

    return 0;
}
