#include <bits/stdc++.h>
using namespace std;
struct Snippet
{
    string Title;
    string Tag;
    string Content;
};
int main(int argc, char *argv[])
{
    //Printing usage when there are no arguments
    if (argc == 1)
    {
        cout<<"\nnvnote - Non-Volatile Snippet Manager\n";
        cout<<"Usage:\n";
        cout<<"     nvnote add \"Title\" \"Tag\" \"Content\"        - Append a new snippet\n";
        cout<<"     nvnote search \"Title\"                         - Retrieve a snippet\n";
        cout<<"     nvnote list                                     - View all snippets\n";
        cout<<"     nvnote delete \"Title\"                         - Remove a snippet\n\n";
        return 0;
    }
    string command = argv[1];
    if (command == "add" && argc == 5)
    {
        ofstream outFile("memos.txt", ios::app);
        if (outFile.is_open())
        {
            outFile<<argv[2]<<"|"<<argv[3]<<"|"<<argv[4]<<"\n";
            outFile.close();
            cout<<"Snippet '"<<argv[2]<<"' saved to nvnote.\n";
        }
        else
        {
            cout<<"Error: Could not save the snippet\n";
        }
        return 0;
    }
    //crud - updation done. for searching, listing and deleting, we need to load data into memory.
    vector <Snippet> reg;
    ifstream inFile ("memos.txt");
    string line;
    if (inFile.is_open())
    {
        while (getline (inFile, line))
        {
            size_t firstPipe = line.find('|');
            size_t secondPipe = line.find ('|', firstPipe+1);
            if (firstPipe != string::npos && secondPipe!= string::npos)
            {
                Snippet snp;
                snp.Title = line.substr(0, firstPipe);
                snp.Tag = line.substr(firstPipe+1, secondPipe- firstPipe-1);
                snp.Content = line.substr(secondPipe + 1);
                reg.push_back(snp);
            }
        }
        inFile.close();
    }
    if (command == "list")
    {
        if (reg.empty())
        {
            cout<<"nvnote is empty\n";
        }
        else
        {
            cout<<"NVNOTE CONTENTS\n";
            for (auto &snp: reg)
            {
                cout<<snp.Title<<" ["<<snp.Tag<<"]\n";
            }
            cout<<"\n\n";
        }
    }
    else if (command == "search" && argc == 3)
    {
        string tosearch = argv[2];
        bool foundflag = false;
        for (auto &snp: reg)
        {
            if (snp.Title == tosearch)
            {
                cout<<"Found....\n";
                cout<<"Tag: ["<<snp.Tag<<"]\n";
                cout<<snp.Content<<"\n\n";
                foundflag = true;
                break;
            }
        }
        if (!foundflag)
        {
            cout<<"[-] Snippet not found.\n";
        }
    }
    //Delete command (read, modify, overwrite)
    else if (command == "delete" && argc == 3)
    {
        string search = argv[2];
        bool found= false;
        for (auto it = reg.begin(); it != reg.end(); it++)
        {
            if (it->Title == search)
            {
                reg.erase(it);
                found = true;
                break;
            }
        }
        if (found)
        {
            ofstream outFile("memos.txt");
            if (outFile.is_open())
            {
                for (auto &snp: reg)
                {
                    outFile<<snp.Title<<"|"<<snp.Tag<<"|"<<snp.Content<<"\n";
                }
                outFile.close();
                cout<<"[+] Snippet '"<<search<<"' deleted successfully.\n";
            }
        }
        else
        {
            cout<<"[-] Snippet '"<<search<<"' not found.\n";
        }
    }
    else
    {
        cout<<"[-] Invalid command or missing arguments. Type 'nvnote' for usage\n";
    }
    return 0;




    //CLI Logic - this intercepts the command line arguments (if it finds any)
    // if (argc > 1)
    // {
    //     string command = argv[1];
    //     if (command == "add" && argc == 5)
    //     {
    //         Snippet temp = {argv[2], argv[3], argv[4]};
    //         reg.push_back(temp);
    //         ofstream outFile("memos.txt");
    //         if (outFile.is_open())
    //         {
    //             for (auto &snp: reg)
    //             {

    //             }
    //         }
    //     }
    // }
    // while (true)
    // {
    //     cout<<"1. Add a new snippet\n2. View all snippets\n3. Search by Title\n4. Exit\n";
    //     cout<<"Enter the number corresponding to its action:\n";
    //     int t;
    //     cin>>t;
    //     cin.ignore();   
    //     if (t == 1)
    //     {
    //         string s[3];
    //         cout<<"Enter its Title:\n";
    //         getline (cin, s[0]);
    //         cout<<"Enter its Tag (e.g., CP_Template, Reminder):\n";
    //         getline (cin, s[1]);
    //         cout<<"Enter its Content:\n";
    //         getline (cin, s[2]);
    //         Snippet temp = {s[0], s[1], s[2]};
    //         reg.push_back(temp);
    //         cout<<"Snippet saved to memory.\n";
    //     }
    //     else if (t == 2)
    //     {
    //         if (reg.empty())
    //         {
    //             cout<<"No snippets added\n";
    //         }
    //         else
    //         {
    //             for (auto &snp: reg)
    //             {
    //                 cout<<"Title: "<<snp.Title<<" | Tag: ["<<snp.Tag<<"]\n";
    //                 cout<<snp.Content<<"\n---------------\n";
    //             }
    //             cout<<'\n';
    //         }
    //     }
    //     else if (t == 3)
    //     {
    //         cout<<"Enter the exact Title to search for:\n";
    //         string searchTitle;
    //         getline (cin, searchTitle);
    //         bool found = false;
    //         for (auto &snp: reg)
    //         {
    //             if (snp.Title == searchTitle)
    //             {
    //                 cout<<"\n---MATCH FOUND---\n";
    //                 cout<<"Tag: ["<<snp.Tag<<"]\n";
    //                 cout<<snp.Content<<"\n----------------\n\n";
    //                 found = true;
    //                 break;
    //             }
    //         }
    //         if (!found)
    //         {
    //             cout<<"\nSnipped not found\n\n";
    //         }
    //     }
    //     else if (t == 4)
    //     {
    //         //write over here whatever the contents are there in the reg vector to a file
    //         ofstream outFile("memos.txt");
    //         if (outFile.is_open())
    //         {
    //             for (auto &snp: reg)
    //             {
    //                 outFile<<snp.Title<<"|"<<snp.Tag<<"|"<<snp.Content<<"\n";
    //             }
    //             outFile.close();
    //             cout<<"Memos saved successfully. Exiting...\n";
    //         }
    //         else
    //         {
    //             cout<<"Error: Could not save.\n";
    //         }
    //         return 0;
    //     }
    //     else
    //     {
    //         cout<<"Wrong Input.\n Saving and then Exitting...\n";
    //         ofstream outFile("memos.txt");
    //         if (outFile.is_open())
    //         {
    //             for (auto &snp: reg)
    //             {
    //                 outFile<<snp.Title<<"|"<<snp.Tag<<"|"<<snp.Content<<"\n";
    //             }
    //             outFile.close();
    //             cout<<"Memos saved successfully. Exiting...\n";
    //         }
    //         else
    //         {
    //             cout<<"Error: Could not save.\n";
    //         }
    //         return 0;
    //     }
    // }
}
