#pragma once

#include <string>
#include <vector>
#include "Post.h"
#include "Time.h"
#include "Stack.h"

using namespace std;

class Profile 
{
private:
    string name;
    string password;
    string city;
    Stack<Post> posts;         
    Time lastLoginTimestamp;

public:
    
    Profile();
    Profile(const string& name, const string& password, const string& city);

    
    string getName() const;
    string getCity() const;
    string getPassword() const;
    void setName(const string& name);
    void setPassword(const string& password);
    void setCity(const string& city);
    void setLastLoginTimestamp(const Time& timestamp);
    void addPost(const Post& post);
    void displayPosts() const;
    void displayProfile();
    Stack<Post> getPosts();
    Time getLastLoginTimestamp() const;
};