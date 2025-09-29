#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Contact {
private:
    string name;
    string phone;
public:
    Contact() {
        name = "";
        phone = "";
    }

    Contact(string n, string p) {
        name = n;
        phone = p;
    }

    void SetName(string n) {
        name = n;
    }

    void SetPhone(string p) {
        phone = p;
    }

    string GetName() {
        return name;
    }

    string GetPhone() {
        return phone;
    }
};

class Node {
public:
    Contact data;
    Node* next;

    Node(Contact c) {
        data = c;
        next = NULL;
    }
};

class PhoneBook {
private:
    Node* head;
public:
    PhoneBook() {
        head = NULL;
    }

    ~PhoneBook() {
        Node* current = head;
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }

    void AddContact(Contact c) {
        Node* newNode = new Node(c);
        if (head == NULL) {
            head = newNode;
        }
        else {
            Node* current = head;
            while (current->next != NULL) {
                current = current->next;
            }
            current->next = newNode;
        }
        cout << "Contact added\n";
    }

    void RemoveContact(string name) {
        if (head == NULL) {
            cout << "Phonebook is empty\n";
            return;
        }
        if (head->data.GetName() == name) {
            Node* toDelete = head;
            head = head->next;
            delete toDelete;
            cout << "Contact removed\n";
            return;
        }
        Node* prev = head;
        Node* current = head->next;
        while (current != NULL) {
            if (current->data.GetName() == name) {
                prev->next = current->next;
                delete current;
                cout << "Contact removed\n";
                return;
            }
            prev = current;
            current = current->next;
        }
        cout << "Contact not found\n";
    }

    void ShowContacts() {
        if (head == NULL) {
            cout << "Phonebook is empty\n";
            return;
        }
        Node* current = head;
        while (current != NULL) {
            cout << "Name: " << current->data.GetName() << "\n";
            cout << "Phone: " << current->data.GetPhone() << "\n\n";
            current = current->next;
        }
    }

    void SaveToFile(string filename) {
        ofstream file(filename);
        if (!file) {
            cout << "Cannot open file for writing\n";
            return;
        }
        Node* current = head;
        while (current != NULL) {
            file << current->data.GetName() << " " << current->data.GetPhone() << "\n";
            current = current->next;
        }
        file.close();
        cout << "Contacts saved\n";
    }

    void LoadFromFile(string filename) {
        ifstream file(filename);
        if (!file) {
            cout << "No existing contacts found\n";
            return;
        }
        Node* current = head;
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        head = NULL;
        string name, phone;
        while (file >> name >> phone) {
            AddContact(Contact(name, phone));
        }
        file.close();
        cout << "Contacts loaded\n";
    }
};

int main() {
    PhoneBook pb;
    pb.LoadFromFile("contacts.txt");
    system("cls"); // Clears the console because i was too lazy to do anything else to make it not show the "contact added" text upon loading.

    int choice;
    while (true) {
        cout << "1. Add contact\n";
        cout << "2. Show contacts\n";
        cout << "3. Remove contact\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (cin.fail()) {
            cin.clear();         
            cin.ignore(1000, '\n'); 
            cout << "Invalid input, please enter a number.\n\n";
            continue;
        }
        // I had to look up how to fix the issue(the if above solves an issue relating to the program just bricking itself if it fails to find the contact)


        if (choice == 1) {
            string name, phone;
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter phone: ";
            cin >> phone;
            pb.AddContact(Contact(name, phone));
        }
        else if (choice == 2) {
            pb.ShowContacts();
        }
        else if (choice == 3) {
            string name;
            cout << "Enter name to remove: ";
            cin >> name;
            pb.RemoveContact(name);
        }
        else if (choice == 4) {
            pb.SaveToFile("contacts.txt");
            break;
        }
    }
}
// I will do the rest of the comments later for the exam, I have the majority of it done except for the edit part which is probably the hardest, but I hope I'll manage