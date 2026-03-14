#include "Profile.h"
Profile::Profile() : name(""), password(""), city(""), lastLoginTimestamp() 
{}
Profile::Profile(const string& name, const string& password, const string& city)
    : name(name), password(password), city(city), lastLoginTimestamp() {}
string Profile::getName() const 
{ 
    return name;
}
void Profile::setName(const string& name)
{ 
    this->name = name; 
}
string Profile::getPassword() const 
{ 
    return password; 
}
void Profile::setPassword(const string& password) 
{ 
    this->password = password; 
}
string Profile::getCity() const 
{ 
    return city;
}
void Profile::setCity(const string& city) 
{ 
    this->city = city; 
}
Time Profile::getLastLoginTimestamp() const 
{ 
    return lastLoginTimestamp; 
}
void Profile::setLastLoginTimestamp(const Time& timestamp) 
{ 
    lastLoginTimestamp = timestamp; 
}
void Profile::addPost(const Post& post) 
{ 
    posts.push(post); 
}
void Profile::displayPosts() const 
{
    Stack<Post> tempStack = posts; 
    while (!tempStack.isEmpty()) 
    {
        tempStack.peek().displayPost();
        tempStack.pop();
    }
}
void Profile::displayProfile() 
{
    cout << "\t\t\t\t\t\t\t\t\t\t  NAME : " << name << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  CITY : " << city << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  LAST LOGIN : ";
    lastLoginTimestamp.printTime();
}
Stack<Post> Profile::getPosts()
{
    return posts;
}

