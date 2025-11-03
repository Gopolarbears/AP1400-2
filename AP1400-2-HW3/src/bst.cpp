#include "bst.h"
#include <iostream>
#include <queue>
#include <iomanip>

BST::Node::Node(int value, Node* left, Node* right) : value{value}, left{left}, right{right} {}

BST::Node::Node() : Node(0, nullptr, nullptr){};

BST::Node::Node(const Node& node) : Node(node.value, node.left, node.right) {}

std::ostream& operator<<(std::ostream& os, const BST::Node& node){
    os << std::left << std::setw(20) << &node << "=> value: " << std::setw(10) << node.value << "left:" << std::setw(15) << &node.left << "right:"<< std::setw(14) << &node.right;
    return os;
}

bool operator==(const BST::Node& node, const int& value) {
    return node.value == value;
}

bool operator==(const int& value, const BST::Node& node) {
    return value == node.value;
}

bool operator<(const BST::Node& node, const int& value) {
    return node.value < value;
}

bool operator<(const int& value, const BST::Node& node) {
    return value < node.value;
}

bool operator>(const BST::Node& node, const int& value) {
    return !(node == value || node < value);
}

bool operator>(const int& value, const BST::Node& node) {
    return !(value == node || value < node);
}

bool operator<=(const BST::Node& node, const int& value) {
    return (node < value || node == value);
}

bool operator<=(const int& value, const BST::Node& node) {
    return (value < node || value == node);
}

bool operator>=(const BST::Node& node, const int& value) {
    return !(node < value);
}

bool operator>=(const int& value, const BST::Node& node) {
    return !(value < node);
}

BST::Node*& BST::get_root() {
    return root;
}

void BST::bfs(std::function<void(Node*& node)> func) const{
    std::queue<Node*> q;
    if (root != nullptr) {
        q.push(root);
    }

    while (!q.empty()) {
        for (int i = q.size(); i > 0; i--) {
            Node* cur = q.front();
            q.pop();
            if (cur->left != nullptr) {
                q.push(cur->left);
            }
            if (cur->right != nullptr) {
                q.push(cur->right);
            }
            func(cur);
        }
    }

}

size_t BST::length() {
    std::queue<Node*> q;
    if (root == nullptr) {
        return 0;
    }
    q.push(root);
    size_t size = 0;

    while (!q.empty()) {
        for (int i = q.size(); i > 0; i--) {
            Node* cur = q.front();
            q.pop();
            if (cur->left != nullptr) {
                q.push(cur->left);
            }
            if (cur->right != nullptr) {
                q.push(cur->right);
            }
            size++;
        }
    }
    return size;
}

bool BST::add_node(int value) {
    if (root == nullptr) {
        root = new Node(value, nullptr, nullptr);
        return true;
    }

    Node* cur = root;
    while (true) {
        if (value == cur->value) {
            return false;
        }
        if (value < cur->value) {
            if (cur->left == nullptr) {
                cur->left = new Node(value, nullptr, nullptr);
                return true;
            } else {
                cur = cur->left;
            }
        } else {
            if (cur->right == nullptr) {
                cur->right = new Node(value, nullptr, nullptr);
                return true;
            } else {
                cur = cur->right;
            }
        }
    }
    return false;
}

BST::Node** BST::find_node(int value) {
    if (root == nullptr) {
        return nullptr;
    }
    Node** cur = &root;
    while (*cur != nullptr) {
        if (value == (*cur)->value) {
            return cur;
        } else if (value < (*cur)->value) {
            cur = &(*cur)->left;
        } else {
            cur = &(*cur)->right;
        }
    }
    return nullptr;
}

BST::Node** BST::find_parrent(int value) {
    if (root == nullptr) {
        return nullptr;
    }
    Node** cur = &root;
    Node** parent = nullptr;
    while (*cur != nullptr) {
        if (value == (*cur)->value) {
            return parent;
        } else if (value < (*cur)->value) {
            parent = cur;
            cur= &(*cur)->left;
        } else {
            parent = cur;
            cur = &(*cur)->right;
        }
    }
    return nullptr;
}

BST::Node** find_min(BST::Node** node) {
    BST::Node** min = node;
    while ((*min)->left != nullptr) {
        min = &(*min)->left;
    }
    return min;
}

BST::Node** find_max(BST::Node** node) {
    BST::Node** max = node;
    while ((*max)->right != nullptr) {
        max = &(*max)->right;
    }
    return max;
}

BST::Node** BST::find_successor(int value) {
    if (root == nullptr) {
        return nullptr;
    }
    Node** cur = &root;
    Node** successor = nullptr;
    while (*cur != nullptr) {
        if (value == (*cur)->value) {
            if ((*cur)->left != nullptr) {
                successor = find_max(&(*cur)->left);
                return successor;
            } else {
                return successor;
            }
        } else if (value < (*cur)->value) {
            cur = &(*cur)->left;
        } else {
            successor = cur;
            cur = &(*cur)->right;
        }
    }
    return successor == nullptr ? nullptr : successor;
}

bool BST::delete_node(int value) {
    Node** toDelte = find_node(value);
    if (toDelte == nullptr) {
        return false;
    }
    Node* target = *toDelte;

    if (target->left && target->right) {
        Node* max = *find_max(&target->left);
        int maxValue = max->value;
        Node** maxParent = find_parrent(max->value);
        if ((*maxParent)->left->value == maxValue) {
            delete (*maxParent)->left;
            (*maxParent)->left = nullptr;
        } else {
            delete (*maxParent)->right;
            (*maxParent)->right = nullptr;
        }
        target->value = maxValue;
        return true;
    }

    Node* child = target->left ? target->left : target->right;
    Node* parent = *find_parrent(value);
    if (!parent) {
        root = child;
        delete target;
        return true;
    }

    if (parent->left == target) {
        parent->left = child;
    } else {
        parent->right = child;
    }
    delete target;
    return true;
}

std::ostream& operator<<(std::ostream& os, BST& bst) {
    os << std::string(80, '*') << '\n';
    bst.bfs([&os](BST::Node*& node) {
        os << *node << '\n';
    });
    os << std::string(80, '*') << '\n';
    return os;
}


BST& BST::operator++() {
    this->bfs([](BST::Node*& node) {
        node->value++;
    });
    return *this;
}

BST BST::operator++(int) {
    BST backup(*this);
    this->bfs([](BST::Node*& node) {
        node->value++;
    });
    return backup;
}

BST::~BST() {
    std::vector<Node*> nodes;
    bfs([&nodes](BST::Node*& node){nodes.push_back(node);});
    for(auto& node: nodes)
        delete node;
}

BST::BST() : root{nullptr} {}

BST::BST(const BST& bst) : BST() {
    std::vector<Node*> nodes;
    bst.bfs([&nodes](BST::Node*& node){
        nodes.push_back(node);
    });
    for (const auto& node : nodes) {
        add_node(node->value);
    }
}

BST::BST(BST&& bst) {
    root = bst.root;
    bst.root = nullptr;
}

BST::BST(std::initializer_list<int> init) : BST() {
    for (const int& value : init) {
        add_node(value);
    }
}

BST& BST::operator=(const BST& bst) {
    if (this == &bst) {
        return *this;
    }
    std::vector<Node*> nodes;
    bst.bfs([&nodes](BST::Node*& node){
        nodes.push_back(node);
    });
    for (const auto& node : nodes) {
        add_node(node->value);
    }
    return *this;
}

BST& BST::operator=(BST&& bst) {
    root = bst.root;
    bst.root = nullptr;
    return *this;
}



