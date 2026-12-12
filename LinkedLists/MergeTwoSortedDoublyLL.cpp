#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;

    Node(int val) {
        data = val;
        next = NULL;
        prev = NULL;
    }
};

// Recursive function to merge two sorted doubly linked lists
Node* mergeDoublyLists(Node* head1, Node* head2) {
    // Base cases
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;

    // Pick the smaller node and wire both 'next' and 'prev' pointers
    if (head1->data <= head2->data) {
        head1->next = mergeDoublyLists(head1->next, head2);
        if (head1->next != NULL) {
            head1->next->prev = head1;
        }
        head1->prev = NULL;
        return head1;
    } 
    else {
        head2->next = mergeDoublyLists(head1, head2->next);
        if (head2->next != NULL) {
            head2->next->prev = head2;
        }
        head2->prev = NULL;
        return head2;
    }
}

void printForward(Node* head) {
    while (head != NULL) {
        cout << head->data << " <-> ";
        head = head->next;
    }
    cout << "NULL" << endl;
}

int main() {
    // Doubly List 1: 1 <-> 3 <-> 5
    Node* head1 = new Node(1);
    head1->next = new Node(3);
    head1->next->prev = head1;
    head1->next->next = new Node(5);
    head1->next->next->prev = head1->next;

    // Doubly List 2: 2 <-> 4 <-> 6
    Node* head2 = new Node(2);
    head2->next = new Node(4);
    head2->next->prev = head2;
    head2->next->next = new Node(6);
    head2->next->next->prev = head2->next;

    Node* mergedHead = mergeDoublyLists(head1, head2);
    printForward(mergedHead);

    return 0;
}
