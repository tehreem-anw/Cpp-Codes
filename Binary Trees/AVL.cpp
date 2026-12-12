struct AVLNode {
    int key;
    int height;
    AVLNode* left;
    AVLNode* right;

    AVLNode(int val) {
        key = val;
        height = 1;
        left = nullptr;
        right = nullptr;
    }
};

// Get height of an AVL node
int getHeight(AVLNode* node) {
    if (node == nullptr) return 0;
    return node->height;
}

// Get balance factor (Left Height - Right Height)
int getBalanceFactor(AVLNode* node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Right Rotation (Fixes Left-Left Imbalance)
AVLNode* rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// Left Rotation (Fixes Right-Right Imbalance)
AVLNode* leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// Insert into AVL Tree with automatic self-balancing rotations
AVLNode* insertAVL(AVLNode* node, int key) {
    // 1. Standard BST Insertion
    if (node == nullptr) return new AVLNode(key);

    if (key < node->key)
        node->left = insertAVL(node->left, key);
    else if (key > node->key)
        node->right = insertAVL(node->right, key);
    else
        return node; // Duplicate keys not allowed

    // 2. Update height of current ancestor node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // 3. Get balance factor to check if node became unbalanced
    int balance = getBalanceFactor(node);

    // 4. Perform Rotations if unbalanced
    // Left-Left Case
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Right-Right Case
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Left-Right Case
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right-Left Case
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Helper to find the smallest node in a subtree (In-Order Successor)
AVLNode* minValNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != nullptr)
        current = current->left;
    return current;
}

// Delete from AVL Tree with automatic self-balancing rotations
AVLNode* deleteNode(AVLNode* r, int v) {
    // 1. Standard BST Deletion
    if (r == nullptr) return nullptr;
    else if (v < r->key) {
        r->left = deleteNode(r->left, v);
    }
    else if (v > r->key) {
        r->right = deleteNode(r->right, v);
    }
    else {
        if (r->left == nullptr) {
            AVLNode* temp = r->right;
            delete r;
            return temp;
        }
        else if (r->right == nullptr) {
            AVLNode* temp = r->left;
            delete r;
            return temp;
        }
        else {
            AVLNode* temp = minValNode(r->right);
            r->key = temp->key;
            r->right = deleteNode(r->right, temp->key);
        }
    }

    // 2. Update height of current ancestor node
    r->height = 1 + max(getHeight(r->left), getHeight(r->right));

    // 3. Get balance factor to check if node became unbalanced
    int bf = getBalanceFactor(r);

    // 4. Perform Rotations if unbalanced
    // Left-Left Case
    if (bf > 1 && getBalanceFactor(r->left) >= 0) {
        return rightRotate(r);
    }
    // Left-Right Case
    if (bf > 1 && getBalanceFactor(r->left) < 0) {
        r->left = leftRotate(r->left);
        return rightRotate(r);
    }
    // Right-Right Case
    if (bf < -1 && getBalanceFactor(r->right) <= 0) {
        return leftRotate(r);
    }
    // Right-Left Case
    if (bf < -1 && getBalanceFactor(r->right) > 0) {
        r->right = rightRotate(r->right);
        return leftRotate(r);
    }

    return r;
}

// In-order traversal for AVL Tree
void inOrderTraversal(AVLNode* root) {
    if (root != nullptr) {
        inOrderTraversal(root->left);
        cout << root->key << " ";
        inOrderTraversal(root->right);
    }
}
