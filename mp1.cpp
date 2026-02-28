#include<iostream>
#include<fstream>
#include<cstring>

using namespace std;

class contact {
private:
    char fname[50], lname[50], address[50], email[50];
    long long phno;

public:
    void createcontact() {
        cin.ignore();
        cout << "Enter your First Name: ";
        cin.getline(fname, 50);

        cout << "Enter the last name: ";
        cin.getline(lname, 50);

        cout << "Enter the phone number: ";
        cin >> phno;

        cin.ignore();
        cout << "Enter address: ";
        cin.getline(address, 50);

        cout << "Enter Email: ";
        cin.getline(email, 50);
    }

    void showcontact() {
        cout << "Name: " << fname << " " << lname << endl;
        cout << "Phone: " << phno << endl;
        cout << "Address:  " << address << endl;
        cout << "Email: " << email << endl;
    }

    void writeonfile() {
        char ch;
        ofstream f1("CMS.txt", ios::app);
        do {
            createcontact();
            f1.write(reinterpret_cast<char*>(this), sizeof(*this));
            cout << "Do you have next data?(y/n)";
            cin >> ch;
        } while (ch == 'y');
        cout << "Contact has been successfully created...";
        f1.close();
    }

    void readfromfile() {
        ifstream f2("CMS.txt");
        if (!f2) {
            cout << "File not found!";
            return;
        }

        cout << "\n=====================================\n";
        cout << "LIST OF CONTACT";
        cout << "\n======================================\n";

        while (f2.read(reinterpret_cast<char*>(this), sizeof(*this))) {
            showcontact();
            cout << "\n===================================\n";
        }

        f2.clear();
        f2.close();
    }

    void searchonfile() {
        ifstream f3("CMS.txt");
        if (!f3) {
            cout << "File not found!";
            return;
        }
        char searchName[100]; // Increase the size to accommodate both first and last names
        cout << "Enter the complete contact name: ";
        cin.ignore();
        cin.getline(searchName, 100);
        bool found = false;
        while (f3.read(reinterpret_cast<char*>(this), sizeof(*this))) {
            char fullName[100]; // Concatenate first and last names
            strcpy(fullName, fname);
            strcat(fullName, " ");
            strcat(fullName, lname);
            if (strcmp(searchName, fullName) == 0) {
                showcontact();
                found = true;
                break;
            }
        }
        if (!found)
            cout << "\n\nNo record found";
        f3.close();
    }

    void deletefromfile() {
        char deleteName[100]; 
        int flag = 0;
        ofstream f4("temp.txt");
        ifstream f5("CMS.txt");
        if (!f5) {
            cout << "File not found!";
            return;
        }

        cout << "Enter contact name to delete: ";
        cin.ignore();
        cin.getline(deleteName, 100);
        while (f5.read(reinterpret_cast<char*>(this), sizeof(*this))) {
            char fullName[100];
            strcpy(fullName, fname);
            strcat(fullName, " ");
            strcat(fullName, lname);
            if (strcmp(deleteName, fullName) != 0) {
                f4.write(reinterpret_cast<char*>(this), sizeof(*this));
            } else
                flag = 1;
        }
        f5.close();
        f4.close();
        remove("CMS.txt");
        rename("temp.txt", "CMS.txt");

        if (flag == 1) {
            cout << "\t Contact Deleted...";
        } else
            cout << "\t Contact not found...";
    }

    void editcontact() {
        char editName[100]; 
        fstream f6("CMS.txt", ios::in | ios::out);
        if (!f6) {
            cout << "File not found!";
            return;
        }
        cout << "Edit contact";
        cout << "\n====================================\n";
        cout << "Enter the complete contact name to be edited: ";
        cin.ignore();
        cin.getline(editName, 100);

        while (f6.read(reinterpret_cast<char*>(this), sizeof(*this))) {
            char fullName[100]; 
            strcpy(fullName, fname);
            strcat(fullName, " ");
            strcat(fullName, lname);
            if (strcmp(editName, fullName) == 0) {
                cout << "Enter new record\n";
                createcontact();
                int pos = -1 * static_cast<int>(sizeof(*this));
                f6.seekp(pos, ios::cur);
                f6.write(reinterpret_cast<char*>(this), sizeof(*this));
                cout << endl<< endl<< "\tContact successfully updated...";
                return;
            }
        }
        cout << "\n\nNo record Found";
        f6.close();
    }
};

int main() {
    system("cls");
    system("Color E5");

    cout << "\n\n\n\n\n\n\t\t\t *WELCOME TO THE CONTACT MANAGEMENT SYSTEM";
     // Wait for user to press Enter
    cout << "\n\n\n\nPress Enter to continue...";
    cin.ignore();  // Clear the newline character left in the buffer
    cin.get();     // Wait for Enter

    contact c1;
   
    while (1) {
         
        int ch;
        system("cls");
        system("Color 03");

        cout << "\n CONTACT MANAGEMENT SYSTEM";
        cout << "\n MAIN MENU";
        cout << "\n========================================\n";
        cout << "[1] Add a new contact\n";
        cout << "[2] List of all contact\n";
        cout << "[3] Search for contact\n";
        cout << "[4] Delete a contact\n";
        cout << "[5] Edit a contact\n";
        cout << "[0] Exit";
        cout << "\n======================================\n";
        cout << "Enter your choice: ";
        cin >> ch;

        switch (ch) {
        case 1:
            system("cls");
            c1.writeonfile();
            break;

        case 2:
            system("cls");
            c1.readfromfile();
            break;

        case 3:
            system("cls");
            c1.searchonfile();
            break;

        case 4:
            system("cls");
            c1.deletefromfile();
            break;

        case 5:
            system("cls");
            c1.editcontact();
            break;
        case 0:
            system("cls");
            cout << "\n\n\n\n\t\tThank you for using CMS." << endl<< endl;
            exit(0);
            break;

        default:
          
            continue;
        }

        int opt;
        cout << "\n\n..::Enter the choice :\n[1] Main menu\t\t[0] Exit\n";
        cin >> opt;
        switch (opt) {
        case 0:
            system("cls");
            cout << "\n\n\n\n\t\tThank you for using CMS." << endl << endl;
            exit(0);
            break;
        default:
      
            continue;
        }
    }
    return 0;
}
