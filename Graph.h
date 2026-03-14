#pragma once

#include <string>
#include "Profile.h"
#include "Message.h"
#include "Notification.h"
#include "Queue.h"
#include "Stack.h"
#include "BST.h"
#include "Vector.h"

using namespace std;
class Graph
{
private:
    struct GraphNode;
    struct GraphNode
    {
        Profile profile;                 
        Queue<string> followRequests;   
        vector<string> followers;         
        vector<string> following;         
        Queue<Notification> notifications; 
        vector<pair<string, Stack<Message>>> messages; 
        GraphNode* next;
        GraphNode(const Profile& profile) : profile(profile), next(nullptr) {}
    };
    BST userBST;
    GraphNode* userListHead; 
    GraphNode* findUser(const string& username) const;
    Stack<Message>* findMessagesWithUser(GraphNode* user, const string& withUsername);
public:
    Graph();
    ~Graph();

    void getFollowRequests(const string& username, Queue<string>& followRequests) const;
    bool isFollowRequestSent(const string& from, const string& to) const;
    vector<string> getFollowersList(const string& username) const;
    bool isAlreadyFollowing(const string& from, const string& to) const;
    void declineFollowRequest(const string& from, const string& to);
    void viewFollowers(const string& username) const;
    void viewFollowing(const string& username) const;
    void acceptFollowRequest(const string& from, const string& to);
    void sendFollowRequest(const string& from, const string& to);
    void searchUser(const string& currentUser, const string& searchUsername) const;

    void viewNotifications(const string& username) const;
    void notifyUser(const string& toUsername, const string& notificationMessage);

    void addUser(const Profile& profile);
    void viewProfile(const string& username) const;
    Profile& getUser(const string& username);
    Profile* getProfileByUsername(const string& username);

    void sendMessage(const string& from, const string& to, const Message& message);
    void viewMessages(const string& username) const;

};
