#include<iostream>
#include<fstream>
using namespace std;

class contact{
    private:
        char fname[50],lname[50],address[50],email[50];
        long long phno;
    public:
    void createcontact()
    {
          cin.ignore(); // Ignore the newline character left in the buffer
    cout << "Enter your First Name: ";
    cin.getline(fname, 50);

    cout << "Enter the last name: ";
    cin.getline(lname, 50);

    cout << "Enter the phone number: ";
    cin >> phno;

    cin.ignore(); // Ignore the newline character left in the buffer
    cout << "Enter address: ";
    cin.getline(address, 50);

    cout << "Enter Email: ";
    cin.getline(email, 50);
    }
    
    void showcontact()
    {
        cout<<"Name: "<<fname<<" "<<lname<<endl;
        cout<<"Phone: "<<phno<<endl;
        cout<<"Address:  "<<address<<endl;
        cout<<"Email: "<<email<<endl; 
    }
 
    void writeonfile(){
        char ch;
        ofstream f1("CMS.txt",  ios::app);
        do{
            createcontact();
            f1.write(reinterpret_cast<char*>(this), sizeof(*this));
            cout<<"Do you have next data?(y/n)";
            cin>>ch;
        }while(ch=='y');
        cout<<"Contact has been successfully created...";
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

    f2.clear(); // Clear the EOF flag
    f2.close();
}



    void searchonfile() {
        ifstream f3("CMS.txt");
        if (!f3){
            cout << "File not found!";
            return;
        }
        long long phone;
        cout<<"Enter the phone number:";
        cin>>phone;
        bool found = false;
        while(f3.read(reinterpret_cast<char*>(this), sizeof(*this))){
            if(phone==phno){
                showcontact();
                found = true;
                break;
            }
        }
        if (!found)
            cout<<"\n\nNo record found";
        f3.close();
    }

    void deletefromfile()
    {
        long long phone;
        int flag=0;
        ofstream f4("temp.txt");   
        ifstream f5("CMS.txt");
        if (!f5){
            cout << "File not found!";
            return;
        }

        cout<<"Enter phone number to delete: ";
        cin>>phone;
        while(f5.read(reinterpret_cast<char*>(this), sizeof(*this)))
        {
            if(phno!=phone)
            {
                f4.write(reinterpret_cast<char*>(this), sizeof(*this));
            }
            else
                flag=1;
        }
        f5.close();
        f4.close();
        remove("CMS.txt");
        rename("temp.txt","CMS.txt");

        if(flag==1)
        {
            cout<<"\t Contact Deleted...";
        }
        else
            cout<<"\t Contact not found...";
    }

    void editcontact()
    {
        long long phone;
        fstream f6("CMS.txt",  ios::in | ios::out);
        if (!f6){
            cout << "File not found!";
            return;
        }
        cout<<"Edit contact";
        cout<<"\n====================================\n";
        cout<<"Enter the phone number to be edited";
        cin>>phone;

        while(f6.read(reinterpret_cast<char*>(this), sizeof(*this)))
        {
            if(phone==phno)
            {
                cout<<"Enter new record\n";
                createcontact();
                int pos = -1 * static_cast<int>(sizeof(*this));  
                f6.seekp(pos, ios::cur);    
                f6.write(reinterpret_cast<char*>(this), sizeof(*this));
                cout<<endl<<endl<<"\tContact successfully updated...";
                return;
            }
        }
        cout<<"\n\nNo record Found";
        f6.close();
    }
};

int main(){
    system("cls");   
    system("Color 3f");  

    cout<<"\n\n\n\t\t *WELCOME TO THE CONTACT MANAGEMENT SYSTEM";
    while(1)
    {
        contact c1;
        int ch;
        system("cls");
        system("Color 03");

        cout<<"\n CONTACT MANAGEMENT SYSTEM";
        cout<<"\n MAIN MENU";
        cout<<"\n========================================\n";
        cout<<"[1] Add a new contact\n";
        cout<<"[2] List of all contact\n";
        cout<<"[3] Search for contact\n";
        cout<<"[4] Delete a contact\n";
        cout<<"[5] Edit a contact\n";
        cout<<"[0] Exit";
        cout<<"\n======================================\n";
        cout<<"Enter your choice: ";
        cin>>ch;

        switch(ch)
        {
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
                cout<<"\n\n\n\n\t\tThank you for using CMS."<<endl<<endl;
                exit(0);
                break;

            default:
                continue;
        }

        int opt;
        cout<<"\n\n..::Enter the choice :\n[1] Main menu\t\t[0] Exit\n";
        cin>>opt;
        switch(opt)
        {
            case 0:
                system("cls");
                cout<<"\n\n\n\n\t\tThank you for using CMS."<<endl<<endl;
                exit(0);
                break;
            default:
                continue;
        }
    }
    return 0;
}
