#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct todolist{
int id;
string task;
};

int ID;
void banner();
void addTask();
void showTask();
int  searchTask();
void deleteTask(); 
void exitTask();


int main(){
system("cls");
while (true)
{
banner();
cout<< "\n Add Task \n";
cout<< "\n Show Task \n";
cout<< "\n Search Task \n";
cout<< "\n Delete Task \n"; 
cout<< "\n Exit Task \n";

int choice ;
cout<< "\n Enter choice: \n";
cin>> choice;
switch (choice)
{
case 1:
addTask();
break ;
case 2:
showTask();
break ;
case 3:
searchTask();
break ;
case 4:
deleteTask();
break ; 
case 5: 
    cout << "\n Exiting program. Goodbye! \n";
    exit(0);
break ;
default:
break;
}

}
return 0;
}

void banner(){
cout<< "---------------------------------- " << endl;
cout<< "\n      My ToDo    "<< endl;
cout<< "---------------------------------- " << endl;
}
// ADDTASK
void addTask(){
system("cls");
banner();
todolist todo;
cout << "Enter new task: " << endl;
cin.get();
getline(cin, todo.task);
char save;
cout << "Save? (y/n): " ;
cin>> save;
if (save == 'y'){
ID++;     // save file as todo.txt
ofstream fout ;
fout.open("todo.txt" , ios::app);   //ios::app means new entery will append in file and old data will also not get deleted
fout << "\n" << ID;
fout << "\n" << todo.task;
fout.close();

char more ;
cout << "Add more task ? (y/n): ";
cin>> more;

if(more =='y'){
 addTask();

}
else{
     system("cls");
     cout << " Added Successfully! " << endl;
    return ;

}
}
system("cls");
}
//SHOWTASK
void showTask(){
     system("cls");
     banner();
     todolist todo;
     ifstream fin;       // reading data from file
     fin.open("todo.txt");
     cout<<"Task: " << endl;
    
     while (!fin.eof())      // end of file( unless file is ending loop will work
    {
    fin >> todo.id;
    fin.ignore();
    getline(fin, todo.task);
    if(todo.task != ""){
       cout << "\t" << todo.id << ": " << todo.task << endl ;
    }
     else{
    cout << "\tEmpty! "<< endl;
    }
}
fin.close();
char exit;
cout << "Exit? (y/n): ";
cin >> exit;
if(exit != 'y'){
   showTask();
}
system("cls");
}
 //SEARCHTASK
int searchTask(){
     system("cls");
     banner();
     int id;
     cout << "Enter task id: " ;
     cin>> id;
     todolist todo;
     ifstream fin("todo.txt");
    while (!fin.eof())
    {
     fin >> todo.id;
     fin.ignore();
     getline(fin, todo.task);
     if(todo.id == id){
         system("cls");
         cout << "\t" << todo.id << ": " << todo.task << endl;
         return id;
    }
}
system("cls");
cout << "Not Found!" << endl;
return 0;
}
 //DELETETASK
void deleteTask(){
     system("cls");
     int id = searchTask();   // it helps user to delete task and show id
     if(id != 0){             // it means if searchtask fn returns 0 then code under if will not work
      char del;               // del is for keyword delete
      cout << "\n\t Delete ? (y/n): ";
      cin >> del;
      if(del == 'y'){
          todolist todo;
          ofstream tempFile;       // temporary file
          tempFile.open("temp.txt");
          ifstream fin;
          fin.open("todo.txt");
          int index =1  ;       // whenever will delete any task it will reorder the index
          while(!fin.eof()){
          fin >> todo.id;
          fin.ignore();
          getline(fin, todo.task);
          if(todo.id != id){
            tempFile << "\n" << index;
            tempFile << "\n" << todo.task;
            index++;
            ID--;
          }
        } 
fin.close();
tempFile.close();         // we dont need todo.txt file now , temp file becomes original
remove("todo.txt");
rename("temp.txt", "todo.txt");
system("cls");
cout << "\n\tDeleted Successfully!" << endl;
}
else{
     system("cls");
     cout<< " Not deleted!" << endl;
}
}
} 
