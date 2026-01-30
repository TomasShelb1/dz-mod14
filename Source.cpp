#include <iostream>
#include <string>

class Contact {
private:
    char* fullName;
    std::string homePhone;
    std::string workPhone;
    std::string mobilePhone;
    std::string additionalInfo;

public:
    Contact()
        : fullName(nullptr), homePhone(""), workPhone(""), mobilePhone(""), additionalInfo("") {
    }

    Contact(std::string name, std::string home, std::string work, std::string mobile, std::string info)
        : homePhone(home), workPhone(work), mobilePhone(mobile), additionalInfo(info) {

        fullName = new char[name.length() + 1];
        for (size_t i = 0; i < name.length(); ++i) {
            fullName[i] = name[i];
        }
        fullName[name.length()] = '\0';
    }

    ~Contact() {
        delete[] fullName;
    }

    std::string getName() {
            return fullName;
    }

    void display() const {
        if (fullName) {
            std::cout << "\nname: " << fullName << "\n"
                << "home: " << homePhone << "\n"
                << "work: " << workPhone << "\n"
                << "mobile: " << mobilePhone << "\n"
                << "info: " << additionalInfo << "\n"
                << "--------------------------" << std::endl;
        }
    }
};

int main() {
    const int capacity = 50;
    Contact* phoneBook[capacity] = { nullptr };
    int count = 0;
    int choice = 0;

    while (true) {
        std::cout << "\n--- phone Book ---\n"
            << "1. add new contact\n"
            << "2. show all contacts\n"
            << "3. search by name\n"
            << "4. delete contact\n"
            << "0. exit\n"
            << "selection: ";

        std::cin >> choice;
        std::cin.ignore();

        if (choice == 0) break;

        if (choice == 1 && count < capacity) {
            std::string n, h, w, m, i;
            std::cout << "\nenter name: "; std::getline(std::cin, n);
            std::cout << "enter home phone: "; std::getline(std::cin, h);
            std::cout << "enter work phone: "; std::getline(std::cin, w);
            std::cout << "enter mobile phone: "; std::getline(std::cin, m);
            std::cout << "enter info: "; std::getline(std::cin, i);

            phoneBook[count++] = new Contact(n, h, w, m, i);
            std::cout << "contact added successfully!\n";
        }
        else if (choice == 2) {
            for (int j = 0; j < count; ++j) {
                if (phoneBook[j] != nullptr) phoneBook[j]->display();
            }
        }
        else if (choice == 3) {
            std::string searchName;
            std::cout << "search name: ";
            std::getline(std::cin, searchName);
            for (int j = 0; j < count; ++j) {
                if (phoneBook[j] != nullptr && phoneBook[j]->getName() == searchName) {
                    phoneBook[j]->display();
                }
            }
        }
        else if (choice == 4) {
            int index;
            std::cout << "enter index to delete: ";
            std::cin >> index;
            std::cin.ignore();
            if (index >= 0 && index < count && phoneBook[index] != nullptr) {
                delete phoneBook[index];
                phoneBook[index] = nullptr;
                std::cout << "contact deleted\n";
            }
        }
    }
    for (int j = 0; j < count; ++j) {
        if (phoneBook[j] != nullptr) delete phoneBook[j];
    }
}