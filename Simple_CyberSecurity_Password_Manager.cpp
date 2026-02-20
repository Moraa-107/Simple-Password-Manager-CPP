#include <iostream>
#include <string>
using namespace std;

class Credential
{
private:
    string website;
    string username;
    string password;

public:
    // Default constructor لازم عشان Array
    Credential() : website(""), username(""), password("") {}

    Credential(string web_s, string us_name, string pass)
        : website(web_s), username(us_name), password(pass) {}

    string getWebsite() const { return website; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }

    void setPassword(string newPass) { password = newPass; }

    void display() const
    {
        cout << "\nThe website is " << website << endl;
        cout << "The username is " << username << endl;
        cout << "The password is " << password << endl;
        cout << "___________________________\n";
    }
};

class PasswordManager
{
private:
    static const int max_size = 100;
    Credential vault[max_size];
    int count;

public:
    // Initialize count
    PasswordManager() : count(0) {}

    void addCredential(string w, string u, string p)
    {
        if (count < max_size)
        {
            vault[count] = Credential(w, u, p);
            count++;
            cout << "Credential added successfully!\n";
        }
        else
        {
            cout << "Error: Vault is full!\n";
        }
    }

    void displayAll() const
    {
        if (count == 0)
        {
            cout << "No saved passwords.\n";
            return;
        }

        for (int i = 0; i < count; i++)
            vault[i].display();
    }

    void searchCredential(string website) const
    {
        bool found = false;
        for (int i = 0; i < count; i++)
        {
            if (vault[i].getWebsite() == website)
            {
                vault[i].display();
                found = true;
                break;
            }
        }
        if (!found)
            cout << "Website not found!\n";
    }

    void deleteCredential(string website)
    {
        bool found = false;
        for (int i = 0; i < count; i++)
        {
            if (vault[i].getWebsite() == website)
            {
                for (int j = i; j < count - 1; j++)
                    vault[j] = vault[j + 1];
                count--;
                found = true;
                cout << "Credential deleted successfully!\n";
                break;
            }
        }
        if (!found)
            cout << "Website not found!\n";
    }

    void updatePassword(string website, string newPassword)
    {
        bool found = false;
        for (int i = 0; i < count; i++)
        {
            if (vault[i].getWebsite() == website)
            {
                vault[i].setPassword(newPassword);
                found = true;
                cout << "Password updated successfully!\n";
                break;
            }
        }
        if (!found)
            cout << "Website not found!\n";
    }
};

int main()
{
    PasswordManager pm;
        int choice;
         do
    {
        cout << "\n===== PASSWORD MANAGER =====\n";
        cout << "1. Add Credential\n";
        cout << "2. View All Credentials\n";
        cout << "3. Search Credential\n";
        cout << "4. Delete Credential\n";
        cout << "5. Update Password\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1)
        {
            string website, username, password;
            cout << "Enter website: ";
            getline(cin, website);
            cout << "Enter username: ";
            getline(cin, username);
            cout << "Enter password: ";
            getline(cin, password);
            pm.addCredential(website, username, password);
        }
        else if (choice == 2)
        {
            pm.displayAll();
        }
        else if (choice == 3)
        {
            string website;
            cout << "Enter website to search: ";
            getline(cin, website);
            pm.searchCredential(website);
        }
        else if (choice == 4)
        {
            string website;
            cout << "Enter website to delete: ";
            getline(cin, website);
            pm.deleteCredential(website);
        }
        else if (choice == 5)
        {
            string website, newPassword;
            cout << "Enter website to update password: ";
            getline(cin, website);
            cout << "Enter new password: ";
            getline(cin, newPassword);
            pm.updatePassword(website, newPassword);
        }
        else if (choice == 6)
        {
            cout << "Exiting program...\n";
        }
        else
        {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
