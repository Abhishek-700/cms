#include<iostream>
#include<conio.h> //for erasing the screen
#include<fstream>
using namespace std;

class contact{
    private:
        char fname[50],lname[50],address[50],email[50];
        long   long phno;
    public:
    void createcontact()
    {
        cout<<"Enter your First Name:";
        cin>>fname;

        cout<<"Enter the last name:";
        cin>>lname;

        cout<<"Enter the phone number:";
        cin>>phno;

        cout<<"Enter address:";
        cin>>address;

        cout<<"Enter Email:";
        cin>>email;


    }
    
    void showcontact()
    {
        cout<<"Name: "<<fname<<" "<<lname<<endl;
        cout<<"Phone: "<<phno<<endl;
        cout<<"Address:  "<<address<<endl;
        cout<<"Email: "<<email<<endl; 
    }
 
    void writeonfile(){   //this function is uesed to write in the file
        char ch;
        ofstream f1;     //using to write some thing in file
        f1.open("CMS.dat",ios::binary|ios::app);  //opening the file in append mode

    do{
        createcontact();
        f1.write(reinterpret_cast<char*>(this),sizeof(*this));  //allow user to enter record
        cout<<"Do you have next  data?(y/n)";
        cin>>ch;
    }while(ch=='y');

    cout<<"contact has been succesfully created...";
    f1.close();
    }
    void readfromfile(){
        ifstream f2;
        f2.open("CMS.dat",ios::binary);

        cout<<"\n=====================================\n";
        cout<<"LIST OF CONTACT";
        cout<<"\n======================================\n";

        while(!f2.eof())
        {
            if(f2.read(reinterpret_cast<char*>(this),sizeof(*this)))
            {
                showcontact();
                cout<<"\n===================================\n";
            }
        
        }
        f2.close();
    }

    void searchonfile() {
        ifstream f3;
        long long phone;
        cout<<"enter the phone number:";
        cin>>phno;
        f3.open("CMS.dat",ios::binary);

        while(!f3.eof()){
            if(f3.read(reinterpret_cast<char*>(this),sizeof(*this)))
            {
                if(phone==phno){
                    showcontact();
                    return;
                }
            }
        }
        cout<<"\n\nNo record found";
        f3.close();
    }
  void deletefromfile()
  {
    long long phone;
    int flag=0;
    ofstream f4;
    ifstream f5;

    f5.open("CMS.dat",ios::binary);
    f4.open("temp.dat",ios::binary);   //it is a temparry file open in write mode

    cout<<"Enter phone number to delete: ";
    cin>>phone;
    while(!f5.eof())
    {
        if(f5.read(reinterpret_cast<char*>(this),sizeof(*this)))
        {
            if(phno!=phone)
            {
                f4.write(reinterpret_cast<char*>(this),sizeof(*this));
            }
            else
            flag=1;

        }
    }
    f5.close();
    f4.close();
    remove("CMS.dat");
    rename("temp.dat","CMS.dat");

    if(flag==1)
    {
        cout<<"\t Contact Delete...";
    }
    else
    cout<<"\t Contact not found...";
  }
  void editcontact()
  {
    long long phone;
    fstream f6;

    cout<<"Edit contact";
    cout<<"\n====================================\n";
    cout<<"Enter the phone number to be edited";
    cin>>phone;

    f6.open("CMS.dat",ios::binary|ios::out|ios::in);   //wanted to read and write the file using same object
    while(!f6.eof())
    {
        if(f6.read(reinterpret_cast<char*>(this),sizeof(*this)))
        {
            if(phone==phno)
            {
                cout<<"Enter new record\n";
                createcontact();
                int pos=-1*sizeof(*this);  //get the position of current record
                f6.seekp(pos,ios::cur);    //move the curson to the position where you want edit the existing record with new record
                f6.write(reinterpret_cast<char*>(this),sizeof(*this));
                cout<<endl<<endl<<"\tcontact successfully updated...";
                return;
            }

        }
    }
    cout<<"\n\nNo record Found";
    f6.close();
  }
};
int main(){
    system("cls");   //for clearing the screen
    system("Color 3f");  // color xy, x is a background color and y is a text color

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
        cout<<"[1]Add a new contact\n";
        cout<<"[2] List of all contact\n";
        cout<<"[3] Search for contact\n";
        cout<<"[4]Delete a contact\n";
        cout<<"[5]Edit a contact\n";
        cout<<"[0]Exit";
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
        cout<<"\n\n..::Enter the choice :\n[1] Main menu\t\t[0]Exit\n";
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











   
