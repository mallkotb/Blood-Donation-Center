#include "BloodDonationCenter.h"
using namespace std;

// Definitions of shared global variables (declared in the header)
DonationUpdate stackArr[MAX];
int top = -1;
int n = MAX;

ScreeningRequest queueArr[QMAX];
int front = -1;
int rear = -1;
int qn = QMAX;

Node* head = nullptr;
BSTNode* root = nullptr;

//================ STACK ================

bool isEmpty() {
	return top == -1;
}
bool isFull() {
	return top == n - 1;

}
int size() {
	return top + 1;

}
void push(DonationUpdate U) {
	if (isFull()) {
		cout << "Stack Overflow" << endl;
	}
	else {
		top++;
		stackArr[top] = U;
		cout << "Update saved: [" << U.action << "] for donor " << U.donorName << " (ID " << U.donorID << ").\n";

	}
}
void pop() {
	if (isEmpty()) {
		cout << "Stack underflow\n";
		return;
	}
	cout << "Removed latest update: [" << stackArr[top].action << "]" << " for donor " << stackArr[top].donorName << " (ID " << stackArr[top].donorID << ").\n";

	top--;
}

void peek() {
	if (isEmpty()) {
		cout << "stack is empty" << endl;
	}
	else {
		cout << "Latest update : ID " << stackArr[top].donorID << " | " << stackArr[top].donorName << " | " << stackArr[top].bloodType << " | " << stackArr[top].action << endl;
	}
}
void display() {
	if (isEmpty()) {
		cout << "stack is empty" << endl;
	}
	else {
		cout << "Recent donation updates:" << endl;
		for (int i = top; i >= 0;i--) {
			cout << " " << (top - i + 1) << " ID" << stackArr[i].donorID << " | " << stackArr[i].donorName << " | " << stackArr[i].bloodType << " | " << stackArr[i].action << endl;
		}

	}
}

//================ INPUT VALIDATION ================

int readInt(const string& msg) {
	int x;
	while (true) {
		cout << msg;
		if (cin >> x) {
			string extra;
			getline(cin, extra);

			bool valid = true;

			for (int i = 0; i < (int)extra.length(); i++) {
				if (extra[i] != ' ' && extra[i] != '\t') {
					valid = false;
					break;
				}
			}
			if (valid == true) {
				return x;
			}
			else {
				cout << "Invalid input! Please enter a whole number.\n";
				continue;
			}

		}
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input! please enter a number.\n";

	}
}
int readPositiveId() {
	int id;
	while (true) {
		id = readInt("Enter donor ID(positive number):");
		if (id > 0) return id;
		cout << "ID must be greater than 0\n";

	}
}
string readName() {
	string s;
	while (true) {
		cout << "Enter donor name:";
		getline(cin, s);
		for (int i = 0; i < (int)s.length(); i++) {
			if (s[i] != ' ' && s[i] != '\t') {
				return s;
			}

		}

		cout << "Name cannot be empty" << endl;
	}
}
bool ValidBloodType(const string& b) {
	string t[8] = { "A+","A-","B+","B-","AB+","AB-","O+","O-" };
	for (int i = 0; i < 8;i++) {
		if (t[i] == b) return true;
	}
	return false;

}
string readBloodType() {
	string b;
	while (true) {
		cout << "Enter blood type(A+,A-,B+,B-,AB+,AB-,O+,O-):";
		getline(cin, b);
		if (ValidBloodType(b)) return b;
		cout << "Invalid blood type" << endl;
	}
}
//================ QUEUE ================

bool qIsEmpty() {
	return (front == -1 || front > rear);
}
bool qIsFull() {
	return (rear - front + 1 == qn) && !qIsEmpty();
}
int qSize() {
	if (qIsEmpty())
		return 0;
	return rear - front + 1;
}

bool qContains(int id) {
	if (qIsEmpty()) return false;
	for (int i = front; i <= rear; i++) {
		if (queueArr[i].donorID == id) return true;
	}
	return false;
}
bool enqueue(ScreeningRequest R) {

	if (qContains(R.donorID)) {
		cout << "Donor is already in the screening line.\n";
		return false;
	}

	if (qIsFull()) {
		cout << "Queue Overflow\n";
		return false;
	}

	if (rear == qn - 1 && front > 0) {
		int count = qSize();

		for (int i = 0; i < count; i++) {
			queueArr[i] = queueArr[front + i];
		}

		front = 0;
		rear = count - 1;
	}

	if (front == -1) {
		front = 0;
	}

	rear++;
	queueArr[rear] = R;

	cout << "Donor " << R.donorName
		<< " (ID " << R.donorID << ")"
		<< " added to the screening line.\n";

	cout << "Position: " << qSize() << endl;

	return true;
}
void dequeue() {
	if (qIsEmpty()) {
		cout << "Queue Underflow (no donors are waiting)" << endl;
		return;
	}
	cout << "Next donor called for screening: ID " << queueArr[front].donorID << " | "
		<< queueArr[front].donorName << " | " << queueArr[front].bloodType << endl;
	front++;
	if (front > rear) {
		front = rear = -1;
	}
}
void qPeek() {
	if (qIsEmpty()) {
		cout << "Queue is empty" << endl;
	}
	else {
		cout << "Next in line : ID " << queueArr[front].donorID << " | "
			<< queueArr[front].donorName << " | " << queueArr[front].bloodType << endl;
	}
}
void qGetRear() {
	if (qIsEmpty()) {
		cout << "Queue is empty" << endl;
	}
	else {
		cout << "Last in line : ID " << queueArr[rear].donorID << " | "
			<< queueArr[rear].donorName << " | " << queueArr[rear].bloodType << endl;
	}
}
void qDisplay() {
	if (qIsEmpty()) {
		cout << "Queue is empty" << endl;
	}
	else {
		cout << "Donors awaiting screening" << endl;
		for (int i = front; i <= rear; i++) {
			cout << " " << (i - front + 1) << " ID " << queueArr[i].donorID << " | "
				<< queueArr[i].donorName << " | " << queueArr[i].bloodType << endl;
		}
	}
}

//================ LINKED LIST ================

void addToBST(DonorProfile D);
void removeFromBST(int id);
void bstUpdate(DonorProfile D);
void addDonorToScreening();
void processScreening();
void recordDonation();

bool lIsEmpty() {
	return head == nullptr;
}

int lSize() {
	int count = 0;
	Node* temp = head;

	while (temp != nullptr) {
		count++;
		temp = temp->next;
	}

	return count;
}

bool lSearch(int id) {
	Node* temp = head;

	while (temp != nullptr) {
		if (temp->data.donorID == id) {
			return true;
		}

		temp = temp->next;
	}

	return false;
}

void insertAtBegin(DonorProfile D) {

	if (lSearch(D.donorID)) {
		cout << "Donor ID already exists.\n";
		return;
	}

	Node* newNode = new Node;

	newNode->data = D;
	newNode->next = head;
	head = newNode;

	addToBST(D);

	cout << "Donor added at the beginning.\n";
}

void insertAtEnd(DonorProfile D) {

	if (lSearch(D.donorID)) {
		cout << "Donor ID already exists.\n";
		return;
	}

	Node* newNode = new Node;

	newNode->data = D;
	newNode->next = nullptr;

	if (head == nullptr) {
		head = newNode;
	}
	else {
		Node* temp = head;

		while (temp->next != nullptr) {
			temp = temp->next;
		}

		temp->next = newNode;
	}
	addToBST(D);

	cout << "Donor added at the end.\n";
}

void insertAfterNode(int id, DonorProfile D) {

	if (lSearch(D.donorID)) {
		cout << "Donor ID already exists.\n";
		return;
	}

	Node* temp = head;

	while (temp != nullptr &&
		temp->data.donorID != id) {

		temp = temp->next;
	}

	if (temp == nullptr) {
		cout << "Donor ID not found.\n";
		return;
	}

	Node* newNode = new Node;

	newNode->data = D;
	newNode->next = temp->next;
	temp->next = newNode;

	addToBST(D);

	cout << "Donor added successfully.\n";
}

void deleteAtBegin() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	Node* temp = head;

	if (qContains(temp->data.donorID)) {
		cout << "Donor is waiting for screening.\n";
		return;
	}

	head = head->next;

	removeFromBST(temp->data.donorID);

	cout << "Deleted donor: "
		<< temp->data.donorName << endl;

	delete temp;
}

void deleteAtEnd() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	if (head->next == nullptr) {
		deleteAtBegin();
		return;
	}


	Node* temp = head;

	while (temp->next->next != nullptr) {
		temp = temp->next;
	}

	Node* last = temp->next;

	if (qContains(last->data.donorID)) {
		cout << "Donor is waiting for screening.\n";
		return;
	}

	cout << "Deleted donor: "
		<< last->data.donorName << endl;

	removeFromBST(last->data.donorID);

	temp->next = nullptr;

	delete last;
}

void deleteNode(int id) {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	if (head->data.donorID == id) {
		deleteAtBegin();
		return;
	}

	Node* temp = head;
	Node* prev = nullptr;

	while (temp != nullptr &&
		temp->data.donorID != id) {

		prev = temp;
		temp = temp->next;
	}

	if (temp == nullptr) {
		cout << "Donor ID not found.\n";
		return;
	}

	if (qContains(id)) {
		cout << "Donor is waiting for screening.\n";
		return;
	}

	prev->next = temp->next;

	removeFromBST(temp->data.donorID);

	cout << "Deleted donor: "
		<< temp->data.donorName << endl;

	delete temp;
}

void lTraversal() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	Node* temp = head;
	cout << "Donor IDs: ";

	while (temp != nullptr) {
		cout << temp->data.donorID << " -> ";

		temp = temp->next;
	}

	cout << "nullptr" << endl;
}
void lDisplay() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	Node* temp = head;

	int count = 1;
	cout << "Registered Donor Profiles:\n";

	while (temp != nullptr) {
		cout << count
			<< ". ID " << temp->data.donorID << " | " << temp->data.donorName << " | " << temp->data.bloodType << " | status: " << temp->data.screeningStatus
			<< " | Donations: " << temp->data.donationCount << endl;

		temp = temp->next;
		count++;
	}
}

void searchDonor(int id) {

	Node* temp = head;

	while (temp != nullptr) {
		if (temp->data.donorID == id) {
			cout << "Donor found:\n";

			cout << "ID: " << temp->data.donorID << endl;

			cout << "Name: " << temp->data.donorName << endl;

			cout << "Blood Type: " << temp->data.bloodType << endl;

			cout << "Screening Status: " << temp->data.screeningStatus << endl;

			cout << "Total Donations: " << temp->data.donationCount << endl;

			return;
		}

		temp = temp->next;
	}

	cout << "Donor ID not found.\n";
}

void lSort() {

	if (lIsEmpty()) {
		cout << "Linked List is empty.\n";
		return;
	}

	Node* current = head;
	Node* index = nullptr;

	DonorProfile temp;

	while (current != nullptr) {

		index = current->next;

		while (index != nullptr) {

			if (current->data.donorID >
				index->data.donorID) {

				temp = current->data;
				current->data = index->data;
				index->data = temp;
			}

			index = index->next;
		}

		current = current->next;
	}

	cout << "Donors sorted by ID successfully.\n";
}

void updateDonor(int id) {

	Node* temp = head;

	while (temp != nullptr) {

		if (temp->data.donorID == id) {

			if (qContains(id)) {
				cout << "Donor is waiting for screening.\n";
				return;
			}
			if (isFull()) {
				cout << "Update history is full.\n";
				return;

			}
			string oldBloodType = temp->data.bloodType;
			temp->data.donorName = readName();
			temp->data.bloodType = readBloodType();

			if (oldBloodType != temp->data.bloodType && temp->data.screeningStatus == "Passed") {
				temp->data.screeningStatus = "Not screened";
			}
			bstUpdate(temp->data);

			DonationUpdate U;

			U.donorID = temp->data.donorID;
			U.donorName = temp->data.donorName;
			U.bloodType = temp->data.bloodType;
			U.action = "Donor profile updated";

			push(U);

			cout << "Donor profile updated successfully.\n";

			return;
		}

		temp = temp->next;
	}

	cout << "Donor ID not found.\n";
}

void clearList() {

	while (head != nullptr) {
		Node* temp = head;
		head = head->next;
		delete temp;
	}
}

//================ LINKED LIST MENU ================
void linkedListMenu() {

	int choice;

	do {

		cout << "\n--- Blood Donation Center: Donor Profiles (Linked List) ---\n";

		cout << "1.Insert donor at beginning\n";
		cout << "2.Insert donor at end\n";
		cout << "3.Insert donor after a specific ID\n";
		cout << "4.Delete donor from beginning\n";
		cout << "5.Delete donor from end\n";
		cout << "6.Delete donor by ID\n";
		cout << "7.Display all donor profiles\n";
		cout << "8.Traverse Linked List\n";
		cout << "9.Search for a donor\n";
		cout << "10.Sort donors by ID\n";
		cout << "11.Update donor profile\n";
		cout << "12.Check if Linked List is empty\n";
		cout << "13.Size of Linked List\n";
		cout << "14.Back to main menu\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1: {

			DonorProfile D;

			D.donorID = readPositiveId();
			D.donorName = readName();
			D.bloodType = readBloodType();

			insertAtBegin(D);
			break;
		}

		case 2: {

			DonorProfile D;

			D.donorID = readPositiveId();
			D.donorName = readName();
			D.bloodType = readBloodType();

			insertAtEnd(D);

			break;
		}

		case 3: {

			int id = readPositiveId();

			DonorProfile D;

			D.donorID = readPositiveId();
			D.donorName = readName();
			D.bloodType = readBloodType();

			insertAfterNode(id, D);

			break;
		}

		case 4:

			deleteAtBegin();
			break;

		case 5:

			deleteAtEnd();
			break;

		case 6: {

			int id = readPositiveId();

			deleteNode(id);

			break;
		}

		case 7:

			lDisplay();
			break;

		case 8:

			lTraversal();
			break;

		case 9: {

			int id = readPositiveId();

			searchDonor(id);

			break;
		}

		case 10:

			lSort();
			break;

		case 11: {

			int id = readPositiveId();

			updateDonor(id);

			break;
		}

		case 12:

			if (lIsEmpty())
				cout << "Linked List is empty.\n";
			else
				cout << "Linked List is not empty.\n";

			break;

		case 13:

			cout << "Current size of Linked List: "
				<< lSize() << endl;

			break;

		case 14:

			break;

		default:

			cout << "Invalid choice! Please try again.\n";
		}

	} while (choice != 14);
}

//================ STACK MENU ================

void stackMenu() {
	int choice;
	do {
		cout << "\n--- Blood Donation Center: Recent Updates (Stack) ---\n";

		cout << "1.Record blood donation\n";
		cout << "2.Remove latest update\n";
		cout << "3.view latest update (peek) \n";
		cout << "4.Display all recent update \n";
		cout << "5.Check if stack is empty \n";
		cout << "6.Check if stack is full \n";
		cout << "7.Size of the stack \n";
		cout << "8.Back to main menu\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1: {
			recordDonation();
			break;
		}
		case 2:
			pop();
			break;

		case 3:
			peek();
			break;

		case 4:
			display();
			break;

		case 5:
			if (isEmpty())
				cout << "Stack is empty.\n";
			else
				cout << "stack is not empty.\n";
			break;

		case 6:
			if (isFull())
				cout << "Stack is full.\n";
			else
				cout << "stack is not full. \n";
			break;

		case 7:
			cout << "Current size of stack:" << size() << "\n";
			break;

		case 8:
			break;

		default:
			cout << "Invalid choice!\n";
		}
	} while (choice != 8);
}
//================ QUEUE MENU ================

void queueMenu() {
	int choice;
	do {
		cout << "\n--- Blood Donation Center: Screening Queue ---\n";

		cout << "1.Add donor to screening line \n";
		cout << "2.Call next donor for screening\n";
		cout << "3.View next donor (peek)\n";
		cout << "4.View last donor in line (rear)\n";
		cout << "5.Display the whole line\n";
		cout << "6.Check if queue is empty\n";
		cout << "7.Check if queue is full\n";
		cout << "8.Size of the queue\n";
		cout << "9.Back to main menu\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1: {
			addDonorToScreening();
			break;
		}
		case 2:
			processScreening();
			break;

		case 3:
			qPeek();
			break;

		case 4:
			qGetRear();
			break;

		case 5:
			qDisplay();
			break;

		case 6:
			if (qIsEmpty())
				cout << "Queue is empty.\n";
			else
				cout << "Queue is not empty.\n";
			break;

		case 7:
			if (qIsFull())
				cout << "Queue is full.\n";
			else
				cout << "Queue is not full.\n";
			break;

		case 8:
			cout << "Current size of queue:" << qSize() << "\n";
			break;

		case 9:
			break;

		default:
			cout << "Invalid choice!\n";
		}
	} while (choice != 9);
}

//================ BINARY SEARCH TREE (BST) ================

BSTNode* getNode(DonorProfile D) {
	BSTNode* newNode = new BSTNode;

	newNode->data = D;
	newNode->left = nullptr;
	newNode->right = nullptr;

	return newNode;
}

bool bstIsEmpty() {
	return root == nullptr;
}

BSTNode* bstInsert(BSTNode* root, DonorProfile D) {

	if (root == nullptr) {
		return getNode(D);
	}

	if (D.donorID < root->data.donorID) {
		root->left = bstInsert(root->left, D);
	}

	else if (D.donorID > root->data.donorID) {
		root->right = bstInsert(root->right, D);
	}

	else {
		cout << "Donor ID already exists.\n";
	}

	return root;
}
BSTNode* bstSearch(BSTNode* root, int id) {

	if (root == nullptr) {
		return nullptr;
	}

	if (root->data.donorID == id) {
		return root;
	}

	if (id < root->data.donorID) {
		return bstSearch(root->left, id);
	}

	else {
		return bstSearch(root->right, id);
	}
}
void bstSearchDonor(int id) {

	BSTNode* result = bstSearch(root, id);

	if (result == nullptr) {

		cout << "Donor not found.\n";
	}

	else {
		cout << "Donor found:\n";

		cout << "ID: " << result->data.donorID << endl;
		cout << "Name: " << result->data.donorName << endl;
		cout << "Blood Type: " << result->data.bloodType << endl;
		cout << "Screening Status: " << result->data.screeningStatus << endl;
		cout << "Total Donations: " << result->data.donationCount << endl;
	}
}
BSTNode* bstMinimum(BSTNode* root) {

	if (root == nullptr) {
		return nullptr;
	}

	BSTNode* current = root;

	while (current->left != nullptr) {
		current = current->left;
	}
	return current;
}

BSTNode* bstMaximum(BSTNode* root) {

	if (root == nullptr) {
		return nullptr;
	}

	BSTNode* current = root;

	while (current->right != nullptr) {
		current = current->right;
	}
	return current;
}

BSTNode* bstDelete(BSTNode* root, int id) {

	if (root == nullptr) {
		return root;
	}

	if (id < root->data.donorID) {
		root->left = bstDelete(root->left, id);
	}

	else if (id > root->data.donorID) {
		root->right = bstDelete(root->right, id);
	}

	else {

		if (root->left == nullptr) {
			BSTNode* temp = root->right;
			delete root;
			return temp;
		}

		if (root->right == nullptr) {
			BSTNode* temp = root->left;
			delete root;
			return temp;
		}

		BSTNode* temp = bstMinimum(root->right);

		root->data = temp->data;

		root->right = bstDelete(
			root->right, temp->data.donorID
		);
	}
	return root;
}

void inorderTraversal(BSTNode* root) {

	if (root == nullptr) {
		return;
	}

	inorderTraversal(root->left);

	cout << root->data.donorID << " ";

	inorderTraversal(root->right);
}

void preorderTraversal(BSTNode* root) {

	if (root == nullptr) {
		return;
	}
	cout << root->data.donorID << " ";

	preorderTraversal(root->left);
	preorderTraversal(root->right);
}

void postorderTraversal(BSTNode* root) {

	if (root == nullptr) {
		return;
	}

	postorderTraversal(root->left);
	postorderTraversal(root->right);

	cout << root->data.donorID << " ";
}

void bstDisplay(BSTNode* root) {

	if (root == nullptr) {
		return;
	}

	bstDisplay(root->left);

	cout << "ID " << root->data.donorID
		<< " | " << root->data.donorName
		<< " | " << root->data.bloodType
		<< " | Status: "
		<< root->data.screeningStatus
		<< " | Donations: "
		<< root->data.donationCount
		<< endl;

	bstDisplay(root->right);
}

int bstSize(BSTNode* root) {

	if (root == nullptr) {
		return 0;
	}

	return 1 + bstSize(root->left)
		+ bstSize(root->right);
}

int bstHeight(BSTNode* root) {

	if (root == nullptr) {
		return -1;
	}

	int leftHeight = bstHeight(root->left);
	int rightHeight = bstHeight(root->right);

	if (leftHeight > rightHeight) {
		return leftHeight + 1;
	}

	else {
		return rightHeight + 1;
	}
}

void bstUpdate(DonorProfile D) {

	BSTNode* result = bstSearch(root, D.donorID);

	if (result != nullptr) {
		result->data = D;
	}
}
void addToBST(DonorProfile D) {
	root = bstInsert(root, D);
}

void removeFromBST(int id) {
	root = bstDelete(root, id);
}
void clearBST(BSTNode* root) {

	if (root == nullptr) {
		return;
	}

	clearBST(root->left);

	clearBST(root->right);

	delete root;
}
Node* findDonor(int id) {

	Node* temp = head;

	while (temp != nullptr) {

		if (temp->data.donorID == id) {
			return temp;
		}

		temp = temp->next;
	}

	return nullptr;
}
//================ SYSTEM INTEGRATION ================
void addDonorToScreening() {

	int id = readPositiveId();

	BSTNode* result = bstSearch(root, id);

	if (result == nullptr) {

		cout << "Donor is not registered.\n";
		return;
	}

	Node* donor = findDonor(id);

	if (donor == nullptr) {

		cout << "Donor record not found.\n";
		return;
	}

	if (qContains(id)) {

		cout << "Donor is already waiting.\n";
		return;
	}

	if (qIsFull()) {

		cout << "Screening queue is full.\n";
		return;
	}

	if (donor->data.screeningStatus == "Passed") {

		cout << "Donor has already passed screening.\n";
		return;
	}

	ScreeningRequest R;

	R.donorID = result->data.donorID;
	R.donorName = result->data.donorName;
	R.bloodType = result->data.bloodType;

	if (enqueue(R)) {

		donor->data.screeningStatus = "Waiting";

		bstUpdate(donor->data);
	}
}
void processScreening() {

	if (qIsEmpty()) {

		cout << "No donors waiting for screening.\n";
		return;
	}

	if (isFull()) {

		cout << "Update history is full.\n";
		return;
	}

	ScreeningRequest R = queueArr[front];

	Node* donor = findDonor(R.donorID);

	if (donor == nullptr) {

		cout << "Donor record not found.\n";
		dequeue();
		return;
	}

	cout << "\nScreening donor: "
		<< R.donorName << endl;

	cout << "1.Screening passed\n";
	cout << "2.Screening failed\n";

	int choice;

	do {

		choice = readInt("Enter screening result: ");

		if (choice != 1 && choice != 2) {

			cout << "Invalid choice.\n";
		}

	} while (choice != 1 && choice != 2);

	DonationUpdate U;

	U.donorID = R.donorID;
	U.donorName = R.donorName;
	U.bloodType = R.bloodType;

	if (choice == 1) {

		donor->data.screeningStatus = "Passed";

		U.action = "Screening passed";

		cout << "Donor passed screening.\n";
	}

	else {

		donor->data.screeningStatus = "Failed";

		U.action = "Screening failed";

		cout << "Donor failed screening.\n";
	}

	bstUpdate(donor->data);

	dequeue();

	push(U);
}
void recordDonation() {

	int id = readPositiveId();

	BSTNode* result = bstSearch(root, id);

	if (result == nullptr) {

		cout << "Donor is not registered.\n";
		return;
	}

	Node* donor = findDonor(id);

	if (donor == nullptr) {

		cout << "Donor record not found.\n";
		return;
	}

	if (donor->data.screeningStatus != "Passed") {

		cout << "Donation rejected.\n";

		cout << "Donor must pass screening first.\n";

		return;
	}

	if (isFull()) {

		cout << "Update history is full.\n";
		return;
	}

	donor->data.donationCount++;

	donor->data.screeningStatus = "Donated";

	bstUpdate(donor->data);

	DonationUpdate U;

	U.donorID = donor->data.donorID;
	U.donorName = donor->data.donorName;
	U.bloodType = donor->data.bloodType;
	U.action = "Donation recorded";

	push(U);

	cout << "Blood donation recorded successfully.\n";

	cout << "Total donations: "
		<< donor->data.donationCount << endl;
}
//================ BST MENU ================
void bstMenu() {

	int choice;

	do {

		cout << "\n--- Blood Donation Center: Donor Lookup (BST) ---\n";

		cout << "1.Insert a donor\n";
		cout << "2.Delete a donor by ID\n";
		cout << "3.Search for a donor by ID\n";
		cout << "4.Display all donors\n";
		cout << "5.Inorder Traversal\n";
		cout << "6.Preorder Traversal\n";
		cout << "7.Postorder Traversal\n";
		cout << "8.Find minimum donor ID\n";
		cout << "9.Find maximum donor ID\n";
		cout << "10.Check if BST is empty\n";
		cout << "11.Size of BST\n";
		cout << "12.Height of BST\n";
		cout << "13.Update donor profile\n";
		cout << "14.Back to main menu\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1: {
			DonorProfile D;
			D.donorID = readPositiveId();
			D.donorName = readName();
			D.bloodType = readBloodType();

			insertAtEnd(D);
			break;
		}
		case 2: {
			int id = readPositiveId();
			deleteNode(id);
			break;
		}

		case 3: {
			int id = readPositiveId();
			bstSearchDonor(id);
			break;
		}
		case 4:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Registered donors sorted by ID:\n";
				bstDisplay(root);
			}
			break;

		case 5:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}

			else {
				cout << "Inorder Traversal: ";
				inorderTraversal(root);
				cout << endl;
			}
			break;

		case 6:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Preorder Traversal: ";
				preorderTraversal(root);
				cout << endl;
			}
			break;

		case 7:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Postorder Traversal: ";
				postorderTraversal(root);
				cout << endl;
			}
			break;

		case 8: {
			BSTNode* result = bstMinimum(root);
			if (result == nullptr) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Minimum Donor ID: "
					<< result->data.donorID << endl;
			}
			break;
		}
		case 9: {
			BSTNode* result = bstMaximum(root);
			if (result == nullptr) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "Maximum Donor ID: "
					<< result->data.donorID << endl;
			}
			break;
		}
		case 10:
			if (bstIsEmpty()) {
				cout << "BST is empty.\n";
			}
			else {
				cout << "BST is not empty.\n";
			}
			break;

		case 11:
			cout << "Current size of BST: "
				<< bstSize(root) << endl;
			break;

		case 12:
			cout << "Height of BST: "
				<< bstHeight(root) << endl;
			break;

		case 13: {
			int id = readPositiveId();
			updateDonor(id);
			break;
		}

		case 14:
			break;

		default:
			cout << "Invalid choice! Please try again.\n";
		}

	} while (choice != 14);
}

//================ MAIN FUNCTION ================
int main() {
	int choice;
	do {
		cout << "\n---------- BLOOD DONATION CENTER ----------\n";

		cout << "1.Recent donation updates (Stack)\n";
		cout << "2.Screening queue (Queue)\n";
		cout << "3.Donor profiles (Linked List)\n";
		cout << "4.Donor lookup by ID (BST)\n";
		cout << "5.Exit\n";

		choice = readInt("Enter your choice: ");

		switch (choice) {

		case 1:
			stackMenu();
			break;
		case 2:
			queueMenu();
			break;
		case 3:
			linkedListMenu();
			break;
		case 4:
			bstMenu();
			break;

		case 5:
			clearList();
			clearBST(root);
			root = nullptr;
			cout << "Exiting program. \n";
			break;
		default:
			cout << "Invalid choice! please try again.\n";
		}
	} while (choice != 5);

	return 0;
}