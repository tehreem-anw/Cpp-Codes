#include<iostream>
using namespace std;
struct Node{
    int val;
    Node* left;
    Node* right;
    Node(int v){
        val = v;
        left = right = NULL;
    }
};

struct Result{
    Node* mrca;
    int depth;
};

Result findMRCAhelper(Node* r){
    if(r == NULL){
        return {NULL, 0};
    }
    Result leftRes = findMRCAhelper(r->left);
    Result rightRes = findMRCAhelper(r->right);

    if(leftRes.depth > rightRes.depth){
        return {leftRes.mrca, leftRes.depth + 1};
    }
    else if(rightRes.depth > leftRes.depth){
        return {rightRes.mrca, rightRes.depth + 1};
    }
    else {      // leftRes.depth == rightRes.depth
        return {r, leftRes.depth + 1};
    }
};

Node* findDeepestMRCA(Node* root){
    return findMRCAhelper(root).mrca;
}
