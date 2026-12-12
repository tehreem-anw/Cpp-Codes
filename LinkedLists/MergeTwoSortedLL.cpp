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

// Recursive function to merge two sorted singly linked lists
Node* mergeSortedLists(Node* head1, Node* head2) {
    // Base cases: if either list is empty, return the rest of the other list
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;

    // Pick the smaller node and link its 'next' to the result of the remaining nodes
    if (head1->data <= head2->data) {
        head1->next = mergeSortedLists(head1->next, head2);
        return head1;
    } 
    else {
        head2->next = mergeSortedLists(head1, head2->next);
        return head2;
    }
}

void printList(Node* head) {
    while (head != NULL) {
        cout << head->data << " -> ";
        head = head->next;
    }
    cout << "NULL" << endl;
}

int main() {
    // List 1: 1 -> 3 -> 5
    Node* head1 = new Node(1);
    head1->next = new Node(3);
    head1->next->next = new Node(5);

    // List 2: 2 -> 4 -> 6
    Node* head2 = new Node(2);
    head2->next = new Node(4);
    head2->next->next = new Node(6);

    Node* mergedHead = mergeSortedLists(head1, head2);
    printList(mergedHead);

    return 0;
}
