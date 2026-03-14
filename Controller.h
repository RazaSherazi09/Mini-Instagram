#pragma once

#include <string>
#include "Graph.h"
#include "Message.h"
#include "Notification.h"
#include "Post.h"
#include "Time.h"
#include "HashTable.h"
#include "StringCheck.h"

using namespace std; 

class Controller
{
private:
    Graph socialNetwork;
    HashTable userCredentials;
    string currentUser;
public:
    Controller();
    void signup(const string& username, const string& password, const string& city);
    bool login(const string& username, const string& password);
    void resetPassword();
    void logout();
    void sendFollowRequest(const string& toUsername);
    void acceptFollowRequest();
    void viewFollowers() const;
    void viewFollowing() const;
    void createPost(const string& content);
    void viewProfile();
    void sendMessage();
    void viewMessages();
    void viewNotifications();
    void searching();
    void displayMenu();
};
