// src/memory/memory_index.cpp — YOU IMPLEMENT. Spec §4.3.

#include "memory/memory_index.h"
#include <algorithm>

// destructor
MemoryIndex::~MemoryIndex() {
    clear();    // call public helper
}

// inserts a Memory Record into a new node in BST
bool MemoryIndex::insert(MemoryRecord rec) {
    if (!root_) {   // empty BST
        root_ = new Node{rec};
        count_++;
        return true;
    }
    Node* cur = root_;
    while (cur) {
        if (rec.id == cur->rec.id) {    // id already in BST
            return false;
        }
        if (rec.id < cur->rec.id) { // place on left side
            if (!cur->left) {   // empty, add as leaf
                cur->left = new Node{rec};
                break;
            }
            else {  // move further down
                cur = cur->left;
            }
        }
        else {  // place on right side
            if (!cur->right) {  // empty, add as leaf
                cur->right = new Node{rec};
                break;
            }
            else {  // move further down
                cur = cur->right;
            }
        }
    }
    count_++;
    return true;
}

// returns a pointer to a MemoryRecord with a specified id
const MemoryRecord* MemoryIndex::find(std::uint64_t id) const {
    if (!root_) {   // empty BST
        return nullptr;
    }
    const Node* cur = root_;
    while (cur) {
        if (id == cur->rec.id) {    // id found, return this memory record
            return &cur->rec;
        }
        if (id < cur->rec.id) { // look on left side
            if (!cur->left) {   // left side empty, id not in BST
                return nullptr;
            }
            else {  // move further down
                cur = cur->left;
            }
        }
        else {  // look on right side
            if (!cur->right) {  // right side empty, id not in BST
                return nullptr;
            }
            else {  // move further down
                cur = cur->right;
            }
        }
    }
    return nullptr; // fallback
}

// removes a node from the BST using its id
bool MemoryIndex::remove(std::uint64_t id) {
    bool removed = false;
    root_ = remove_node(root_, id, &removed);   // call private helper
    if (removed) {
        count_--;   // decrement count here
    }
    return removed;
}

std::size_t MemoryIndex::size() const noexcept { return count_; }

// returns the height of a node
std::size_t MemoryIndex::height() const {
    return height_of(root_);    // call private helper
}

// calls function fn on every node in BST Inorder
void MemoryIndex::for_each_in_order(const std::function<void(const MemoryRecord&)>& fn) const {
    in_order(root_, fn);    // call private helper
}

// clears the root tree
void MemoryIndex::clear() {
    destroy(root_); // call private helper on root
    root_ = nullptr;
    count_ = 0;
}

// private helper for clear(), clears a given subtree
void MemoryIndex::destroy (Node* n) {
    if (!n) {   // n does not exist, nothing to free
        return;
    }
    destroy(n->left);   // destroy left subtree bottom up
    destroy(n->right);  // destroy right subtree bottom up
    delete n;   // delete this node
}

// private helper for height()
std::size_t MemoryIndex::height_of(const Node* n) {
    if (!n) {   // n does not exist, height 0
        return 0;
    }
    std::size_t height_left = height_of(n->left);   // find height of left subtree recursively
    std::size_t height_right = height_of(n->right); // find height of right subtree recursively
    return 1 + std::max(height_left, height_right);    // height = 1 + max height of left/right trees
}

// private helper for for_each_in_order()
void MemoryIndex::in_order(const Node* n, const std::function<void(const MemoryRecord&)>& fn) {
    if (!n) {   // n does not exist, return
        return;
    }
    in_order(n->left, fn);  // smaller ids first
    fn(n->rec); // call fn on n
    in_order(n->right, fn); // larger ids last
}

// private helper for remove()
MemoryIndex::Node* MemoryIndex::remove_node(Node* n, std::uint64_t id, bool* removed) {
    if (!n) {   // n does not exist, return nullptr
        return nullptr;
    }
    // search
    if (id < n->rec.id) {   // id is smaller
        n->left = remove_node(n->left, id, removed);
        return n;
    }
    if (id > n->rec.id) {   // id is larger
        n->right = remove_node(n->right, id, removed);
        return n;
    }
    *removed = true;    // id is not smaller or larger and exists, it must already be found
    // removal
    if (!n->left) { // no children or right child only (case 1 or case 2 with right child)
        Node* r = n->right; // r takes place of n
        delete n;
        return r;   // return new root
    }
    if (!n->right) {    // left child only (case 2 with left child)
        Node* r = n->left;  // r takes place of n
        delete n;
        return r;   // return new root
    }
    // 2 children, find in-order successor (case 3)
    Node* successor = n->right;
    while (successor->left) {   // find smallest node greater than n
        successor = successor->left;
    }
    n->rec = successor->rec;    // swap successor memory record into Node n
    n->right = remove_node(n->right, successor->rec.id, removed);    // remove the successor node, we already swapped the memory record
    return n;
}
