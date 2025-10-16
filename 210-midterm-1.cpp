//we are choosing to include these libraries so that we can program an input output stream and access the rand() function so that
//we may populate our data with random data values every time we call the rand() function
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

//declaring and initializing the constant values that will be used throughout the code for
//the minimum number, maximum number, minimum list size, and maximum list size
const int MIN_NR = 10, MAX_NR = 99, MIN_LS = 5, MAX_LS = 20;

//declaring and initializing the doubly linked list class type with its member variables and functions
class DoublyLinkedList {
//declaring the private class variables and structures that can only be accessed directly by other class functions
private:
    //declaring the Node struct that will be our object that we will be accessing and manipulating within our program
    struct Node {
        //declaring the data integer, which is what will contain the actual value of the variable that is populating this node
        int data;
        //declaring the prev pointer for our current node, which will point to the node that precedes the current node
        Node* prev;
        //declaring the next pointer for our current node, which will point to the node that comes after the current node
        Node* next;
        //parameter constructor for our node, which will accept an integer value and initializes the prev and next pointers with nullptr
        Node(int val, Node* p = nullptr, Node* n = nullptr) {
            //functions within the constructor that sets the private member values equal to values obtained from the arguments
            data = val; 
            prev = p;
            next = n;
        }
    };

    //declares the head pointer of the Node struct, which is the first node within our doubly linked list if one is present
    Node* head;
    //declares the tail pointer of the Node struct, which is the last node within our doubly linked list if one is present
    Node* tail;

//declaring our public class functions, which are the functions that can be accessed by class objects within our main program using the dot operator
public:
    //default constructor that initializes the head and tail pointer to a nullptr value
    DoublyLinkedList() { head = nullptr; tail = nullptr; }

    //a void function used to input a specific value, which is the int value argument, into a designated position that is denoted by the int position argument
    void insert_after(int value, int position) {
        //if the designated position is 0, then the program will output the message telling the user that the position must be greater than 0
        if (position < 0) {
            cout << "Position must be >= 0." << endl;
            //when this function is called, the program returns to main()
            return;
        }

        //creates a new node to be inserted into the list with the designated value
        Node* newNode = new Node(value);
        //if there is no head value for the node, that means the list is empty, therefore we set the newNode to be both the head and the tail of the list
        if (!head) {
            head = tail = newNode;
            //when this function is called, the program returns to main()
            return;
        }

        //generates a temporary node pointer that points to the head of the list
        Node* temp = head;
        //for loop that traverses the linked list until it reaches one spot before the designated position
        for (int i = 0; i < position && temp; ++i)
            temp = temp->next;

        //if the temp node pointer becomes a nullptr upon completing its traversal of the list, then we will return this error message denoting that we have exceeded the list size
        if (!temp) {
            cout << "Position exceeds list size. Node not inserted.\n";
            //since we have exceeded list size, we will now delete the newNode object as we cannot insert it into the list
            delete newNode;
            //when this function is called, the program returns to main()
            return;
        }

        //if the temp node is still present, then we will set the newNode->next node equal to the temp->next node
        //and set the newNode->prev node equal to the current temp node, as this shows that we are now in the desired position we denoted earlier
        newNode->next = temp->next;
        newNode->prev = temp;
        //if there is a temp->next Node, we will set the node that comes before the temp->next node equal to newNode
        if (temp->next)
            temp->next->prev = newNode;
        //if there is no temp->next node, then we will set the tail node equal to the newNode
        else
            tail = newNode;
        temp->next = newNode;
    }

    //void function that deletes a designated value accepted by the argument
    void delete_val(int value) {
        //if there is no head, that means the list is empty and we will return to main
        if (!head) return;

        //declares and initializes a temporary node and sets it equal to the head node
        Node* temp = head;
        
        //while loop that traverese the list while there is still a node at the current position and until the current node's data is equal to the value from the argument
        while (temp && temp->data != value)
            temp = temp->next;

        //if that value is not found, then we will return to main
        if (!temp) return; 

        //if that value is found and the is a temp->prev node, then we will set the node that comes after the temp->prev node equal to the temp->next node
        if (temp->prev)
            temp->prev->next = temp->next;
        //if there is not temp->prev then we will set the head node equal to the temp->next node
        else
            head = temp->next; 

        //if that value is found and the is a temp->next node, then we will set the node that comes before the temp->next node equal to the temp->prev node
        if (temp->next)
            temp->next->prev = temp->prev;
        //if there is not temp->next then we will set the tail node equal to the temp->next node
        else
            tail = temp->prev; 
        //we then delete the temp node, which removes the value of the argument from our list
        delete temp;
    }

    //void function that deletes a value based on the position value from the argument
    void delete_pos(int pos) {
        //if there is no head value, then the list is empty and we weill output this message and return to main
        if (!head) {
            cout << "List is empty." << endl;
            return;
        }
        
        //if the position is denoted as the first position, which is also the head node, then we will remove the first value on that list using the pop_front() function
        if (pos == 1) {
            pop_front();
            return;
        }
        
        //declares and initializes a temporary node equal to the head node
        Node* temp = head;
        
        //for loop that traverses the linked list to find the designated position and ends one place before it
        for (int i = 1; i < pos; i++){
            //if that position is not found on the list, then we will output this message and return to main
            if (!temp) {
                cout << "Position doesn't exist." << endl;
                return;
            }
            //otherwise, we will continue traversing the list
            else
                temp = temp->next;
        }
        //if upon traversing the list, that position is not found we will output this message and return to the main function
        if (!temp) {
            cout << "Position doesn't exist." << endl;
            return;
        }
        //if there is no temp->next node, we will use the pop_back() function to remove the tail node of the list
        if (!temp->next) {
            pop_back();
            return;
        }
        
        //declares a new node that will be populated with the values of the nodes around our temp node, so that we can remove the node at the the designated position from the list
        Node* tempPrev = temp->prev;
        tempPrev->next = temp->next;
        temp->next->prev = tempPrev;
        delete temp;
    }

    //void function that adds a node to the tail end of the list
    void push_back(int v) {
        //generates a new node and populates it with the designated value
        Node* newNode = new Node(v);
        //if there is no tail, then we set the new node equal to the head and the tail
        if (!tail)
            head = tail = newNode;
        //otherwise, we set the newNode equal to the tail node only and replaces the tail->next node with the newNode
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
    
    //void function that adds a node to the head end of the list
    void push_front(int v) {
        //generates a new node and populates it with the designated value
        Node* newNode = new Node(v);
        //if there is no head, then we set the new node equal to the head and the tail
        if (!head)
            head = tail = newNode;
        //otherwise, we set the newNode equal to the head node only and replaces the head->prev node with the newNode
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }
    
    //void function that removes the head value from the list
    void pop_front() {
        //if there is no head value then we output this message and return to the main function
        if (!head) {
            cout << "List is empty." << endl;
            return;
        }

        //declares and initializes a new temporary node for the head
        Node * temp = head;

        //if there is a head->next node, then we set that equal to the new head node and set the head->prev value to the nullpty to indicate the former head is not head->prev still
        if (head->next) {
            head = head->next;
            head->prev = nullptr;
        }
        //if there is no head->next value, then we set the head and tail value to the nullptr
        else
            head = tail = nullptr;
        //deletes the node at the former head position
        delete temp;
    }
    //void function that removes the tail value from the list
    void pop_back() {
        //if there is no tail node then we output this message and return to the main function
        if (!tail) {
            cout << "List is empty." << endl;
            return;
        }
        //declares and initializes a new temporary node for the tail
        Node * temp = tail;

        //if there is a tial->prev node, then we set that equal to the new tail node and set the tail->next value to the nullpty to indicate the former tail is not tail->next still
        if (tail->prev) {
            tail = tail->prev;
            tail->next = nullptr;
        }
        //if there is no tail->prev value, then we set the head and tail value to the nullptr
        else
            head = tail = nullptr;
        //deletes the node at the former tail position
        delete temp;
    }

    //deconstructor of the doubly linked list to delete the list upon termination of its use
    ~DoublyLinkedList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    
    //void function that displays every other element in the list
    void every_other_element() {
        //declares and initializes a current node for the head and a count integer to track what position we are at
        Node* current = head;
        int count = 1;
        //if the list is empty, output this message and return to main
        if(!current) {
            cout << "List is empty.\n";
            return;
        }

        //while there is a current node, check if the current count's remainder is zero upon dividing it by 2 and if it is not, that means the node is in an odd and will be outputted
        while (current) {
            if (count % 2 != 0) {
                cout << current->data << " ";
            }

            //sets the current node equal to current->next and adds 1 to the count
            current = current->next;
            count++;
        }

        cout << endl;
    }
    
    //void function to output the entire list
    void print() {
        Node* current = head;
        //if the list is empty, output this message and return to main
        if (!current) {
            cout << "List is empty." << endl;
            return;
        }
        //while there is a current value, we will find the value of the current node and output it until we reach the end of the list 
        while (current) {
            cout << current->data << " ";
            //sets the current node equal to current->next
            current = current->next;
        }
        cout << endl;
    }

    //void function to output the list in reverse
    void print_reverse() {
        Node* current = tail;
        //if the list is empty, output this message and return to main
        if (!current) { 
            cout << "List is empty." << endl;
            return;
        }
        //while there is a current value, we will find the value of the current node and output it until we reach the start of the list 
        while (current) {
            cout << current->data << " ";
            //sets the current node equal to current->prev
            current = current->prev;
        }
        cout << endl;
    }
};

int main() {
    //necessary function to ensure that when the rand() function is called we generate new numbers each time
    srand(time(0));

    //declares a DoublyLinkedList object
    DoublyLinkedList list;
    //determines the size of the list based on our maximum and minimum size constants
    int size = rand() % (MAX_LS-MIN_LS+1) + MIN_LS;

    //for loop that continuously generates a random number to populate the class object until enough nodes have been generated to fill the list, using our maximum and minimum number values
    for (int i = 0; i < size; ++i)
        list.push_back(rand() % (MAX_NR-MIN_NR+1) + MIN_NR);

    //outputs the full list to demonstrate it is filled
    cout << "List forward: "; 
    list.print();

    //outputs every other element of the list
    cout << "Every other element in the list: ";
    list.every_other_element();

    return 0;
}