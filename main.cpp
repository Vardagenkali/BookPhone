#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

class Contact {
protected:
    string name;
    string phone;

public:
    Contact(string name, string phone) : name(name), phone(phone) {}
    virtual ~Contact() {}

    string getName() const { return name; }
    string getPhone() const { return phone; }

    virtual void display() const {
        cout << "Name: " << name << endl;
        cout << "Phone: " << phone << endl;
    }

    virtual string serialize() const {
        return name + "\n" + phone + "\n";
    }
};

class PersonalContact : public Contact {
private:
    string nickname;

public:
    PersonalContact(string name, string phone, string nickname)
        : Contact(name, phone), nickname(nickname) {}

    void display() const override {
        Contact::display();
        cout << "Nickname: " << nickname << endl;
    }

    string serialize() const override {
        return "Personal\n" + Contact::serialize() + nickname + "\n";
    }
};

class BuisnessContact : public Contact {
private:
    string company;

public:
    BuisnessContact(string name, string phone, string company)
        : Contact(name, phone), company(company) {}

    void display() const override {
        Contact::display();
        cout << "Company: " << company << endl;
    }

    string serialize() const override {
        return "Buisness\n" + Contact::serialize() + company + "\n";
    }
};

class PhoneBook {
private:
    vector<Contact*> contacts;

public:
    ~PhoneBook() {
        for (auto c : contacts)
            delete c;
    }

    void addContact(Contact* c) {
        contacts.push_back(c);
    }

    void displayAll() const {
        for (const auto& c : contacts) {
            c->display();
            cout << "------------------\n";
        }
    }

    void removeContact(const string& name) {
        contacts.erase(remove_if(contacts.begin(), contacts.end(),
            [&](Contact* c) {
                if (c->getName() == name) {
                    delete c;
                    return true;
                }
                return false;
            }), contacts.end());
    }

    void findContact(const string& key) const {
        auto it = find_if(contacts.begin(), contacts.end(),
            [&](Contact* c) {
                return c->getName() == key || c->getPhone() == key;
            });

        if (it != contacts.end()) {
            (*it)->display();
        } else {
            cout << "Not found\n";
        }
    }

    void saveToFile(const string& filename) {
        ofstream file(filename);
        for (const auto& c : contacts) {
            file << c->serialize();
        }
    }
};

class Menu {
private:
    PhoneBook phoneBook;

public:
    void run() {
        int choice;

        do {
            cout << "\n1.Add\n2.Remove\n3.Find\n4.Show\n5.Save\n0.Exit\n";
            cin >> choice;
            cin.ignore();

            switch (choice) {
            case 1: add(); break;
            case 2: remove(); break;
            case 3: find(); break;
            case 4: phoneBook.displayAll(); break;
            case 5: phoneBook.saveToFile("phonebook.txt"); break;
            }
        } while (choice != 0);
    }

    void add() {
        int type;
        cout << "1.Personal 2.Buisness: ";
        cin >> type;
        cin.ignore();

        string name, phone, extra;

        cout << "Name: ";
        getline(cin, name);
        cout << "Phone: ";
        getline(cin, phone);

        if (type == 1) {
            cout << "Nickname: ";
            getline(cin, extra);
            phoneBook.addContact(new PersonalContact(name, phone, extra));
        } else {
            cout << "Company: ";
            getline(cin, extra);
            phoneBook.addContact(new BuisnessContact(name, phone, extra));
        }
    }

    void remove() {
        string name;
        cout << "Name to remove: ";
        getline(cin, name);
        phoneBook.removeContact(name);
    }

    void find() {
        string key;
        cout << "Name or phone: ";
        getline(cin, key);
        phoneBook.findContact(key);
    }
};

int main() {
    Menu menu;
    menu.run();
    return 0;
}