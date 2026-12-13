#ifndef BLOOD_DONATION_CENTER_H
#define BLOOD_DONATION_CENTER_H

#include <iostream>
#include <string>
using namespace std;

// Constants
constexpr int MAX = 100;
constexpr int QMAX = 100;

// Data structures
struct DonationUpdate {
    int donorID = 0;
    string donorName;
    string bloodType;
    string action;
};
struct ScreeningRequest {
    int donorID = 0;
    string donorName;
    string bloodType;
};
struct DonorProfile {
    int donorID = 0;
    string donorName;
    string bloodType;
    string screeningStatus = "Not screened";
    int donationCount = 0;
};
struct Node {
    DonorProfile data;
    Node* next = nullptr;
};
struct BSTNode {
    DonorProfile data;
    BSTNode* left = nullptr;
    BSTNode* right = nullptr;
};

// Shared global variables 
extern DonationUpdate stackArr[MAX];
extern int top;
extern int n;

extern ScreeningRequest queueArr[QMAX];
extern int front;
extern int rear;
extern int qn;

extern Node* head;
extern BSTNode* root;

// Stack functions
bool isEmpty();
bool isFull();
int size();
void push(DonationUpdate U);
void pop();
void peek();
void display();
void stackMenu();

// Input validation functions
int readInt(const string& msg);
int readPositiveId();
string readName();
bool ValidBloodType(const string& b);
string readBloodType();

// Queue functions
bool qIsEmpty();
bool qIsFull();
int qSize();
bool qContains(int id);
bool enqueue(ScreeningRequest R);
void dequeue();
void qPeek();
void qGetRear();
void qDisplay();
void queueMenu();

// Linked list functions
bool lIsEmpty();
int lSize();
bool lSearch(int id);
void insertAtBegin(DonorProfile D);
void insertAtEnd(DonorProfile D);
void insertAfterNode(int id, DonorProfile D);
void deleteAtBegin();
void deleteAtEnd();
void deleteNode(int id);
void lTraversal();
void lDisplay();
void searchDonor(int id);
void lSort();
void updateDonor(int id);
void clearList();
void linkedListMenu();

// Binary search tree functions
BSTNode* getNode(DonorProfile D);
bool bstIsEmpty();
BSTNode* bstInsert(BSTNode* root, DonorProfile D);
BSTNode* bstSearch(BSTNode* root, int id);
void bstSearchDonor(int id);
BSTNode* bstMinimum(BSTNode* root);
BSTNode* bstMaximum(BSTNode* root);
BSTNode* bstDelete(BSTNode* root, int id);
void inorderTraversal(BSTNode* root);
void preorderTraversal(BSTNode* root);
void postorderTraversal(BSTNode* root);
void bstDisplay(BSTNode* root);
int bstSize(BSTNode* root);
int bstHeight(BSTNode* root);
void bstUpdate(DonorProfile D);
void addToBST(DonorProfile D);
void removeFromBST(int id);
void clearBST(BSTNode* root);
Node* findDonor(int id);
void bstMenu();

// System integration functions
void addDonorToScreening();
void processScreening();
void recordDonation();

#endif // BLOOD_DONATION_CENTER