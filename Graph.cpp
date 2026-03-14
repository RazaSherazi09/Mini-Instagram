#include "Graph.h"
#include <iostream>
using namespace std;
Graph::Graph() : userListHead(nullptr) {}
Graph::~Graph() 
{
    GraphNode* current = userListHead;
    while (current != nullptr)
    {
        GraphNode* temp = current;
        current = current->next;
        delete temp;
    }
}
void Graph::addUser(const Profile& profile) 
{
    if (findUser(profile.getName()) != nullptr) 
    {
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << USER ALREADY EXIST >>" << endl << endl;
        return;
    }
    GraphNode* newNode = new GraphNode(profile);
    newNode->next = userListHead;
    userListHead = newNode;
    userBST.insert(profile.getName(), &newNode->profile);

    cout << endl << "\t\t\t\t\t\t\t\t\t\t  << ACCOUNT CREATED SUCCESSFULLY >>" << endl << endl;
}
Graph::GraphNode* Graph::findUser(const string& username) const
{
    GraphNode* current = userListHead;
    while (current != nullptr)
    {
        if (current->profile.getName() == username) 
        {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}
Profile& Graph::getUser(const string& username)
{
    GraphNode* user = findUser(username);
    if (!user) {
        throw runtime_error("USER NOT FOUND" + username);
    }
    return user->profile;
}
Profile* Graph::getProfileByUsername(const string& username)
{
    GraphNode* current = userListHead;
    while (current != nullptr)
    {
        if (current->profile.getName() == username)
        {
            return &current->profile;
        }
        current = current->next;
    }
    return nullptr;
}
Stack<Message>* Graph::findMessagesWithUser(GraphNode* user, const string& withUsername)
{
    for (auto& conversation : user->messages) 
    {
        if (conversation.first == withUsername) 
        {
            return &conversation.second;
        }
    }
    return nullptr;
}
void Graph::sendFollowRequest(const string& from, const string& to) 
{
    GraphNode* fromUser = findUser(from);
    GraphNode* toUser = findUser(to);
    if (!fromUser || !toUser) 
    {
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << INVALID USER >>" << endl << endl;
        return;
    }
    toUser->followRequests.enqueue(from);
    toUser->notifications.enqueue(Notification(from + " SENT YOU A FOLLOW REQUEST ! ", from, "<< FOLLOW REQUEST >>"));

    cout <<endl<<"\t\t\t\t\t\t\t\t\t\t  << " << from << " SEND FOLLOW REQUEST TO  " << to << " SUCCESSFULLY >>" << endl << endl;
}
void Graph::acceptFollowRequest(const string& from, const string& to)
{
    GraphNode* fromUser = findUser(from);
    GraphNode* toUser = findUser(to);
    if (!fromUser || !toUser)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << INVALID USERS >>" << endl<<endl;
        return;
    }
    Queue<string> requestsCopy = toUser->followRequests;
    bool requestFound = false;
    Queue<string> tempQueue;
    while (!requestsCopy.isEmpty()) 
    {
        string requester = requestsCopy.peekFront();
        if (requester == from) 
        {
            requestFound = true;
        }
        else 
        {
            tempQueue.enqueue(requester);
        }
        requestsCopy.dequeue();
    }
    if (!requestFound) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO PENDING REQUEST >>" << from << endl;
        return;
    }
    toUser->followers.push_back(from);
    fromUser->following.push_back(to);
    toUser->followRequests.dequeue();
    fromUser->notifications.enqueue(Notification(to + " ACCEPTED YOUR FOLLOW REQUEST !", to, "<< FOLLOW ACCEPTED >>"));
    while (!tempQueue.isEmpty()) 
    {
        toUser->followRequests.enqueue(tempQueue.peekFront());
        tempQueue.dequeue();
    }
}
void Graph::viewFollowers(const string& username) const
{
    GraphNode* user = findUser(username);
    if (!user) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t << USER NOT FOUND >> "<< username << endl;
        return;
    }
    cout << "\t\t\t\t\t\t\t\t\t\t || FOLLOWERS OF " << username << " ||" << endl;
    int count = 1;
    for (const string& follower : user->followers) 
    {
        cout <<"\t\t\t\t\t\t\t\t\t\t "<< count << "." << follower << endl;
        count++;
    }
    cout << endl;
    if (count == 1)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t << NO FOLLOWERS YET >> " << endl;
    }
}
void Graph::viewFollowing(const string& username) const
{
    GraphNode* user = findUser(username);
    if (!user) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t << USER NOT FOUND >> " << username << endl;
        return;
    }
    int count = 1;
    cout << "\t\t\t\t\t\t\t\t\t\t || PEOPLE " << username << " FOLLOWING ||"<<endl;
    for (const string& following : user->following)
    {
        cout <<"\t\t\t\t\t\t\t\t\t\t "<< count << "." << following << endl;
        count++;
    }
    if (count == 1)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t << NO PEOPLE FOLLOWING YET >> " << endl;
    }
}
void Graph::sendMessage(const string& from, const string& to, const Message& message)
{
    GraphNode* fromUser = findUser(from);
    GraphNode* toUser = findUser(to);
    if (!fromUser || !toUser) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t << INVALID USER >> " << endl;
        return;
    }
    Stack<Message>* fromMessages = findMessagesWithUser(fromUser, to);
    if (!fromMessages) {
        fromUser->messages.push_back({ to, Stack<Message>() });
        fromMessages = &fromUser->messages.back().second;
    }
    fromMessages->push(message);
    Stack<Message>* toMessages = findMessagesWithUser(toUser, from);
    if (!toMessages) 
    {
        toUser->messages.push_back({ from, Stack<Message>() });
        toMessages = &toUser->messages.back().second;
    }
    toMessages->push(message);
    toUser->notifications.enqueue(Notification("NEW MESSAGE FROM " + from + " ! ", from, "<<MESSAGE>>"));

    cout <<endl<<"\t\t\t\t\t\t\t\t\t\t << MESSAGE SENT SUCCESSFULLY FROM " << from << " TO " << to << " >>" << endl;
}
void Graph::viewMessages(const string& username) const
{
    GraphNode* user = findUser(username);
    if (!user)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << USER NOT FOUND: " << username << " >>" << endl;
        return;
    }
    if (user->messages.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO MESSAGES TO DISPLAY >>" << endl;
        return;
    }
    cout << "\t\t\t\t\t\t\t\t\t\t  || MESSAGE LIST ||" << endl;
    int count = 1;
    vector<string> userList;
    for (const auto& conversation : user->messages)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  " << count++ << ". " << conversation.first << endl;
        userList.push_back(conversation.first);
    }

    cout << "\t\t\t\t\t\t\t\t\t\t  SELECT A USER TO VIEW MESSAGES [ 1-" << userList.size() << " ] : ";
    int choice;
    while (!(cin >> choice) || choice < 1 || choice > userList.size())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\t\t\t\t\t\t\t\t\t\t  << INVALID CHOICE >>" << endl;
        cout << "\t\t\t\t\t\t\t\t\t\t  TRY AGAIN: ";
    }
    cin.ignore();
    cout << endl;
    string selectedUser = userList[choice - 1];
    bool foundConversation = false;
    for (const auto& conversation : user->messages)
    {
        if (conversation.first == selectedUser)
        {
            const Stack<Message>& messages = conversation.second;
            if (messages.isEmpty())
            {
                cout << "\t\t\t\t\t\t\t\t\t\t  << NO MESSAGES WITH " << selectedUser << " >>" << endl;
                return;
            }

            cout << "\t\t\t\t\t\t\t\t\t\t  || MESSAGES WITH " << selectedUser << " ||" << endl << endl;
            Stack<Message> tempStack = messages;
            int messageCount = 1;

            while (!tempStack.isEmpty())
            {
                const Message& msg = tempStack.peek();
                Time temp = msg.getSendTimestamp();
                cout << "\t\t\t\t\t\t\t\t\t\t  " << messageCount++ << ". " << msg.getContent()
                    << " ( SENT BY: " << msg.getSender() << " / SENT AT : " << temp.getDate() << " / " << temp.getTime() << " )" << endl;
                tempStack.pop();
            }
            foundConversation = true;
            break; 
        }
    }
    if (!foundConversation)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO MESSAGES WITH " << selectedUser << " >>" << endl;
    }
}
void Graph::viewNotifications(const string& username) const
{
    GraphNode* user = findUser(username);
    if (!user)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << USER NOT FOUND: " << username << " >>" << endl;
        return;
    }

    Queue<Notification>& notifications = user->notifications;

    if (notifications.isEmpty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO NOTIFICATIONS >>" << endl;
        return;
    }
    cout << "\t\t\t\t\t\t\t\t\t\t  || NOTIFICATIONS ||" << endl;
    cout << endl;
    while (!notifications.isEmpty())
    {
        notifications.peekFront().displayNotification();
        notifications.dequeue();
        cout << endl;
    }
}
void Graph::getFollowRequests(const string& username, Queue<string>& followRequests) const
{
    GraphNode* user = findUser(username);
    if (!user)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << USER NOT FOUND: " << username << " >>" << endl;
        return;
    }
    while (!followRequests.isEmpty())
    {
        followRequests.dequeue();
    }
    Queue<string> tempQueue = user->followRequests;
    while (!tempQueue.isEmpty())
    {
        followRequests.enqueue(tempQueue.peekFront());
        tempQueue.dequeue();
    }
}
void Graph::notifyUser(const string& username, const string& notificationMessage) 
{
    GraphNode* user = findUser(username);
    if (!user)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << USER NOT FOUND >>" << username << endl;
        return;
    }
    user->notifications.enqueue(Notification(notificationMessage,username,"<< SYSTEM >>"));
}
bool Graph::isFollowRequestSent(const string& from, const string& to) const
{
    GraphNode* toUser = findUser(to);
    if (!toUser) return false;

    Queue<string> tempQueue = toUser->followRequests;
    while (!tempQueue.isEmpty()) 
    {
        if (tempQueue.peekFront() == from) return true;
        tempQueue.dequeue();
    }
    return false;
}
bool Graph::isAlreadyFollowing(const string& from, const string& to) const 
{
    GraphNode* fromUser = findUser(from);
    if (!fromUser) return false;
    for (const string& following : fromUser->following) 
    {
        if (following == to) return true;
    }
    return false;
}
void Graph::declineFollowRequest(const string& from, const string& to)
{
    GraphNode* toUser = findUser(to);
    if (!toUser) return;
    Queue<string> tempQueue;
    while (!toUser->followRequests.isEmpty()) 
    {
        if (toUser->followRequests.peekFront() != from) 
        {
            tempQueue.enqueue(toUser->followRequests.peekFront());
        }
        toUser->followRequests.dequeue();
    }
    while (!tempQueue.isEmpty()) 
    {
        toUser->followRequests.enqueue(tempQueue.peekFront());
        tempQueue.dequeue();
    }
}
void Graph::viewProfile(const string& username) const
{
    GraphNode* user = findUser(username);
    if (!user) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << USER NOT FOUND : " << username << " >>" << endl;
        return;
    }
    user->profile.displayProfile();
    cout << "\t\t\t\t\t\t\t\t\t\t  FOLLOWERS: " << user->followers.size() << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  FOLLOWING: " << user->following.size() << endl;
    Stack<Post> temp = user->profile.getPosts();
    cout << endl << endl;
    if (temp.isEmpty()) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO POSTS TO DISPLAY >>" << endl;
    }
    else 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  || POSTS ||" << endl<<endl;
        int postCount = 1;
        while (!temp.isEmpty())
        {
            Post currentPost = temp.peek();
            cout << "\t\t\t\t\t\t\t\t\t\t  " << postCount++ << " . "<< currentPost.getContent()<< " (CREATED AT : " << currentPost.getTime()<< " ) " << endl;
            temp.pop();
        }
    }
    cout << endl;
}
void Graph::searchUser(const string& currentUser, const string& searchUsername) const
{
    Profile* searchedProfile = userBST.search(searchUsername);
    if (!searchedProfile)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << USER NOT FOUND : " << searchUsername << " >>" << endl;
        return;
    }
    GraphNode* searchedUserNode = findUser(searchUsername);
    if (!searchedUserNode)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << ERROR: USER NODE NOT FOUND IN GRAPH >>" << endl;
        return;
    }
    GraphNode* currentUserNode = findUser(currentUser);
    if (!currentUserNode)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << CURRENT USER NOT FOUND >>" << endl;
        return;
    }
    bool isFollowing = false;
    for (const string& following : currentUserNode->following)
    {
        if (following == searchUsername)
        {
            isFollowing = true;
            break;
        }
    }
    cout << "\t\t\t\t\t\t\t\t\t\t  || PROFILE ||" << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  NAME : " << searchedProfile->getName() << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  FOLLOWERS : " << searchedUserNode->followers.size() << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  FOLLOWING : " << searchedUserNode->following.size() << endl;
    cout << endl << endl;
    if (isFollowing)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  || POSTS ||" << endl;
        Stack<Post> posts = searchedProfile->getPosts();
        int count = 1;
        while (!posts.isEmpty())
        {
            Post currentPost = posts.peek();
            cout << "\t\t\t\t\t\t\t\t\t\t  " << count++ << ". " << currentPost.getContent()
                << " ( CREATED AT : " << currentPost.getTime()<< " )" << endl;
            posts.pop();
        }
        if (count == 1)
        {
            cout << "\t\t\t\t\t\t\t\t\t\t  << NO POST YET >>" << endl;
        }
    }
    else
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << FOLLOW THIS USER TO VIEW POSTS >>" << endl;
    }
}
vector<string> Graph::getFollowersList(const string& username) const
{
    GraphNode* user = findUser(username);
    if (!user)
    {
        throw runtime_error("USER NOT FOUND" + username);
    }
    return user->followers;
}