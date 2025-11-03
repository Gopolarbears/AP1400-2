#ifndef BST_H
#define BST_H

#include <functional>
#include <iostream>

class BST {
public:

    class Node {
    public:
        Node(int value, Node* left, Node* right);
        Node();
        Node(const Node& node);
        friend std::ostream& operator<< (std::ostream& os, const BST::Node& node);
        friend bool operator==(const Node& node, const int& value);
        friend bool operator==(const int& value, const Node& node);
        friend bool operator<(const Node& node, const int& value);
        friend bool operator<(const int& value, const Node& node);
        friend bool operator>(const Node& node, const int& value);
        friend bool operator>(const int& value, const Node& node);
        friend bool operator<=(const Node& node, const int& value);
        friend bool operator<=(const int& value, const Node& node);
        friend bool operator>=(const Node& node, const int& value);
        friend bool operator>=(const int& value, const Node& node);
        

        int value;
        Node* left;
        Node* right;
    };

    Node*& get_root();
    void bfs(std::function<void(Node*& node)> func) const;
    size_t length();
    bool add_node(int value); 
    Node** find_node(int value);
    Node** find_parrent(int value);
    Node** find_successor(int value);
    bool delete_node(int value);
    friend std::ostream& operator<<(std::ostream& os, BST& bst);
    BST& operator++();
    BST operator++(int);
    ~BST();
    BST();
    BST(const BST& bst);
    BST(BST&& bst);
    BST(std::initializer_list<int> init);
    BST& operator=(const BST& bst);
    BST& operator=(BST&& bst);

private:
    Node* root;
};

#endif //BST_H