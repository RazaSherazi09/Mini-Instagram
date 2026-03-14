#pragma once
#include<string>
#include"Profile.h"
class BST 
{
private:
    struct Node
    {
        string username;
        Profile* profile;
        Node* left;
        Node* right;
        Node(const string& uname, Profile* p) : username(uname), profile(p), left(nullptr), right(nullptr) {}
    };
    Node* root;
    Node* insert(Node* root, const string& username, Profile* profile) 
    {
        if (!root) return new Node(username, profile);
        if (username < root->username)
            root->left = insert(root->left, username, profile);
        else if (username > root->username)
            root->right = insert(root->right, username, profile);
        return root;
    }
    Node* search(Node* root, const string& username) const
    {
        if (!root || root->username == username)
            return root;
        if (username < root->username)
            return search(root->left, username);
        return search(root->right, username);
    }
public:
    BST() : root(nullptr) {}
    void insert(const string& username, Profile* profile) 
    {
        root = insert(root, username, profile);
    }
    Profile* search(const string& username) const 
    {
        Node* result = search(root, username);
        return result ? result->profile : nullptr;
    }
};
