// ============================================================
// BTree.h
// CS 201 - Project 3: Hospital Simulation
//
// A generic, header-only B-Tree that maps keys to values.
// Used twice in the project:
//     BTree<PatientKey, Patient*>   (patient records)
//     BTree<DoctorKey,  Doctor*>    (doctor records)
//
// Implements the CLRS-style B-Tree with minimum degree t:
//   - every node except the root holds between t-1 and 2t-1 keys
//   - the root holds between 1 and 2t-1 keys (0 if the tree is empty)
//   - an internal node with n keys has exactly n+1 children
//   - all leaves are at the same depth
//
// Operations (as required by the assignment):
//   insert(key, value)  - single-pass insert; splits full nodes on the
//                         way down so we never have to back up
//   search(key)         - returns a pointer to the stored value, or
//                         nullptr if the key is not in the tree
//
// Small extras used by the simulation / visualizer (not deletion):
//   size(), empty(), height(), forEach(fn)
//
// Requirements on the key type K:
//   - operator<  (strict weak ordering)
//   - copy constructible
// Keys are unique: inserting a key that already exists is rejected.
// ============================================================

#ifndef BTREE_H
#define BTREE_H

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

// ------------------------------------------------------------
// BTreeNode
// One node of the tree. Holds parallel vectors of keys and values
// and (for internal nodes) child pointers.
// ------------------------------------------------------------
template <typename K, typename V>
struct BTreeNode {
    std::vector<K> keys;                  // sorted keys stored in this node
    std::vector<V> values;                // values[i] belongs to keys[i]
    std::vector<BTreeNode*> children;     // empty for leaves, keys.size()+1 otherwise
    bool leaf;                            // true if this node has no children

    explicit BTreeNode(bool isLeaf) : leaf(isLeaf) {}

    // A node is full when it holds the maximum 2t-1 keys.
    bool isFull(int t) const {
        return static_cast<int>(keys.size()) == 2 * t - 1;
    }
};

// ------------------------------------------------------------
// BTree
// ------------------------------------------------------------
template <typename K, typename V>
class BTree {
public:
    using Node = BTreeNode<K, V>;

    // Create an empty tree with minimum degree t (t >= 2).
    explicit BTree(int minDegree = 3) : t_(minDegree), root_(nullptr), size_(0) {
        if (t_ < 2) {
            throw std::invalid_argument("BTree minimum degree t must be >= 2");
        }
    }

    // The tree owns its nodes, so it is not copyable.
    BTree(const BTree&) = delete;
    BTree& operator=(const BTree&) = delete;

    ~BTree() { destroy(root_); }

    // --------------------------------------------------------
    // insert
    // Adds (key, value). Returns true on success, false if the key
    // already exists (the tree is left unchanged in that case).
    // --------------------------------------------------------
    bool insert(const K& key, const V& value) {
        // Keys are unique, so reject duplicates up front.
        if (search(key) != nullptr) {
            return false;
        }

        // Empty tree: create the root as a leaf holding the first key.
        if (root_ == nullptr) {
            root_ = new Node(true);
            root_->keys.push_back(key);
            root_->values.push_back(value);
            ++size_;
            return true;
        }

        // If the root is full, the tree grows in height: make a new root
        // and split the old root into two children beneath it.
        if (root_->isFull(t_)) {
            Node* newRoot = new Node(false);
            newRoot->children.push_back(root_);
            splitChild(newRoot, 0);
            root_ = newRoot;
        }

        insertNonFull(root_, key, value);
        ++size_;
        return true;
    }

    // --------------------------------------------------------
    // search
    // Returns a pointer to the value stored under key, or nullptr if
    // the key is absent. The pointer allows the caller to read or
    // modify the stored value in place.
    // --------------------------------------------------------
    V* search(const K& key) const {
        Node* node = root_;
        while (node != nullptr) {
            // Find the first key in this node that is >= the search key.
            std::size_t i = 0;
            while (i < node->keys.size() && node->keys[i] < key) {
                ++i;
            }

            // Found an exact match (key is not less than keys[i] and
            // keys[i] is not less than key).
            if (i < node->keys.size() && !(key < node->keys[i])) {
                return &node->values[i];
            }

            // Not in this node; a leaf means the key does not exist.
            if (node->leaf) {
                return nullptr;
            }

            // Otherwise descend into the child that could contain the key.
            node = node->children[i];
        }
        return nullptr;
    }

    // --------------------------------------------------------
    // Convenience accessors
    // --------------------------------------------------------
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    int minDegree() const { return t_; }

    // Number of levels in the tree (0 if empty, 1 if only the root).
    int height() const {
        int h = 0;
        for (Node* n = root_; n != nullptr; n = n->leaf ? nullptr : n->children[0]) {
            ++h;
        }
        return h;
    }

    // --------------------------------------------------------
    // forEach
    // Visits every (key, value) pair in sorted key order. Handy for
    // listing all patients/doctors in the visualizer.
    // --------------------------------------------------------
    void forEach(const std::function<void(const K&, V&)>& fn) const {
        traverse(root_, fn);
    }

private:
    int t_;             // minimum degree
    Node* root_;        // root of the tree (nullptr when empty)
    std::size_t size_;  // number of keys stored

    // --------------------------------------------------------
    // splitChild
    // Splits the full child parent->children[i] (which has 2t-1 keys)
    // into two nodes of t-1 keys each. The median key moves up into
    // the parent at position i.
    // --------------------------------------------------------
    void splitChild(Node* parent, int i) {
        Node* full = parent->children[i];
        Node* right = new Node(full->leaf);

        // Right sibling takes the upper t-1 keys (and values).
        right->keys.assign(full->keys.begin() + t_, full->keys.end());
        right->values.assign(full->values.begin() + t_, full->values.end());

        // If internal, the right sibling also takes the upper t children.
        if (!full->leaf) {
            right->children.assign(full->children.begin() + t_, full->children.end());
            full->children.erase(full->children.begin() + t_, full->children.end());
        }

        // Save the median, then shrink the left node to the lower t-1 keys.
        K medianKey = full->keys[t_ - 1];
        V medianValue = full->values[t_ - 1];
        full->keys.erase(full->keys.begin() + (t_ - 1), full->keys.end());
        full->values.erase(full->values.begin() + (t_ - 1), full->values.end());

        // Insert the median into the parent and link the new right sibling.
        parent->keys.insert(parent->keys.begin() + i, medianKey);
        parent->values.insert(parent->values.begin() + i, medianValue);
        parent->children.insert(parent->children.begin() + i + 1, right);
    }

    // --------------------------------------------------------
    // insertNonFull
    // Inserts into the subtree rooted at node, which is guaranteed
    // not to be full. Any full child is split before we descend into
    // it, so a split never needs to propagate back upward.
    // --------------------------------------------------------
    void insertNonFull(Node* node, const K& key, const V& value) {
        // Position of the first key greater than the new key.
        int i = static_cast<int>(node->keys.size());
        while (i > 0 && key < node->keys[i - 1]) {
            --i;
        }

        if (node->leaf) {
            // Leaf: slide in the new key at its sorted position.
            node->keys.insert(node->keys.begin() + i, key);
            node->values.insert(node->values.begin() + i, value);
            return;
        }

        // Internal node: split the target child first if it is full.
        if (node->children[i]->isFull(t_)) {
            splitChild(node, i);
            // The median moved up into node->keys[i]; decide which side to use.
            if (node->keys[i] < key) {
                ++i;
            }
        }
        insertNonFull(node->children[i], key, value);
    }

    // In-order traversal helper for forEach().
    void traverse(Node* node, const std::function<void(const K&, V&)>& fn) const {
        if (node == nullptr) return;
        for (std::size_t i = 0; i < node->keys.size(); ++i) {
            if (!node->leaf) traverse(node->children[i], fn);
            fn(node->keys[i], node->values[i]);
        }
        if (!node->leaf) traverse(node->children.back(), fn);
    }

    // Recursively free every node (called from the destructor).
    // Note: stored values (e.g. Patient*) are NOT deleted here; whoever
    // allocated them (the Hospital) is responsible for freeing them.
    void destroy(Node* node) {
        if (node == nullptr) return;
        for (Node* child : node->children) {
            destroy(child);
        }
        delete node;
    }
};

#endif // BTREE_H