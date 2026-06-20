#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
#include<sstream>
#include<cctype>
#include<cstdlib>
#include<ctime>
#include<regex>
#include<chrono>
#include<conio.h>
#include<windows.h>


using namespace std;

#define RESET       "\033[0m"
#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"
#define BOLD        "\033[1m"
#define UNDERLINE   "\033[4m"

class LoginManager{
	public:
		bool login(string *user){
		    string confirmPasskey="1234", passkey;
		    bool valid;
		    int choice;
		    do {
		        system("cls");
		        cout<<BOLD<<CYAN<<"______Welcome to the Library System______"<<RESET<<endl;
		        cout<<BOLD<<"Press 1. Signup"<<RESET<<endl;
		        cout<<BOLD<<"Press 2. Login"<<RESET<<endl;
				cout<<BOLD<<"Press 3. Exit"<<RESET<<endl;
		        cout<<BOLD<<"Enter your choice: "<<RESET;
		        cin>>choice;
		        if(cin.fail()){
		        	cin.clear();
		        	cin.ignore(1000,'\n');
		        	cout<<RED<<"Invalid Option! Please Enter a number!"<<RESET<<endl;
		        	system("pause");
		        	continue;
				}
				if(choice==3){
					cout<<YELLOW<<"Exiting.... GoodBye!"<<RESET<<endl;
					exit(0);
				}
				if(choice!=1 && choice!=2){
					cout<<RED<<"Invaild Input!"<<RESET<<endl;
					system("pause");
					continue;
				}
		        valid=true;
		        system("cls");
		        do{
		        	cout<<BOLD<<CYAN<<"====Authentication===="<<RESET<<endl;
			        cout<<BOLD<<"Are you a Librarian or Member?(Type usertype)"<<RESET<<endl;
			        cout<<BOLD<<"Enter your usertype: "<<RESET;
			        cin>>*user;
			        if(*user=="exit") return false;
			        if(*user!="Librarian" && *user!="librarian" && *user!="Member" && *user!="member"){
			        	cout<<RED<<"INVALID ROLE! Please enter 'Librarian' or 'Member'"<<RESET<<endl;
			        	valid=false;
					}else{
						valid=true;
					}
				}while(!valid);
				system("cls");
		        if(*user=="Librarian" || *user=="librarian"){
		            do{
		                valid=true;
		                do{
		                    valid=true;
		                    cout<<CYAN<<"Pass Key is '1234'"<<RESET<<endl;
		                    cout<<"Enter Passkey (or type 'exit' to cancel): ";
		                    cin>>passkey;
		                    if(passkey=="exit") return false;
		                    for(char ch:passkey){
		                        if(!(ch>='0' && ch<='9')){
		                            cout<<RED<<"Invalid Passkey! Only digits allowed"<<RESET<<endl;
		                            valid=false;
		                            break;
		                        }
		                    }
		                }while(!valid);
		                cin.ignore(120,'\n');
		                if(passkey==confirmPasskey){
		                    return handleUser("Admin_Login.txt");
		                }else{
		                    cout<<RED<<"INVALID Passkey!"<<RESET<<endl;
		                    valid=false;
		                }
		            }while(!valid);
		            if (choice==2) {
		                return handleUser("Member_login.txt");
		            }else if(choice==1){
		                return Signup("Member_login.txt");
		            }else{
		            	cout<<RED<<"Invalid Choice!"<<RESET<<endl;
					}
		        }else if(*user=="Member" || *user=="member"){
		            if (choice==2) {
		                return handleUser("Member_login.txt");
		            }else if(choice==1){
		                return Signup("Member_login.txt");
		            }else{
		            	cout<<RED<<"Invalid Choice!"<<RESET<<endl;
					}
				}
		        system("pause");
		    }while(!valid);
		    return false;
		}
		
	protected:
		bool handleUser(const string &filename){
			char choice;
			do{
				cout<<BOLD<<GREEN<<"Press 1 for Login"<<RESET<<endl;
				cout<<BOLD<<GREEN<<"Press 2 for Signup"<<RESET<<endl;
				cout<<"Enter your choice: ";
				cin>>choice;
				cin.ignore(120,'\n');
				if(choice=='1'){
					while(!Authentication(filename)){
						cout<<RED<<"Try Again!"<<RESET<<endl;	
					}	
					return true;
				}else if(choice=='2'){
					if(Signup(filename)){
						cout<<GREEN<<"Signup Successful.\nNow Login....."<<RESET<<endl;
						return Authentication(filename);
					}else{
						cout<<RED<<"Signup Failed!"<<RESET<<endl;
					}
				}else if(choice!='1' && choice!='2'){
					cout<<RED<<"INVALID CHOICE!"<<RESET<<endl;
				}
			}while(choice!='1' && choice!='2');
			return false;
		}
		bool Authentication(const string &filename1){
		    string username, password;
		    bool valid;
		    do{
				valid=true;
				cout<<"Enter Username: ";
				cin>>username;
				for(char ch:username){
					if (!((ch>=33 && ch<=63) || (ch>=65 && ch<=126))){
						cout<<RED<<"Incorrect Username! Username cannot have characters other than alphabets and numbers"<<RESET<<endl;
						valid=false;
						break;
					}
				}
			}while(!valid);
		    cout<<"Enter Password: ";
		    password = getMaskedPassword();
		    ifstream file(filename1);
		    if(!file.is_open()){
		        cout << RED << "Error opening file!" << RESET << endl;
		        return false;
		    }
		    string line;
		    getline(file, line);
		    while(getline(file, line)){
		    	istringstream iss(line);
		    	string firstName, lastName, fileUsername, email, filePassword;
        		iss>>firstName>>lastName>>fileUsername>>email>>filePassword;
        		if(fileUsername==username && filePassword==password){
            		cout<<GREEN<<"Login Successful"<<RESET<<endl;
            		return true;
				}
			}
			cout<<RED<<"Invalid username or password!"<<RESET<<endl;
    		return false;
		}
		bool Signup(const string &filename2){
			string firstName, lastName, username, email, password, strength;
			int choose;
			bool valid;
			do{
				valid=true;
				cout<<"Enter First Name: ";
				cin>>firstName;
				for(char ch:firstName){
					if (!((ch>=65 && ch<=90) || (ch>=97 && ch<=122))){
						cout<<RED<<"Incorrect First Name! First Name cannot have characters other than alphabets "<<RESET<<endl;
						valid=false;
						break;
					}
				}
			}while(!valid);
			do{
				valid=true;
				cout<<"Enter Last Name: ";
				cin>>lastName;
				for(char ch:lastName){
					if (!((ch>=65 && ch<=90) || (ch>=97 && ch<=122))){
						cout<<RED<<"Incorrect Last Name! Last Name cannot have characters other than alphabets "<<RESET<<endl;
						valid=false;
						break;
					}
				}
			}while(!valid);
			do{
				valid=true;
				cout<<"Enter Username: ";
				cin>>username;
				for(char ch:username){
					if (!((ch>=33 && ch<=63) || (ch>=65 && ch<=126))){
						cout<<RED<<"Incorrect Username! Username cannot have characters other than alphabets and numbers"<<RESET<<endl;
						valid=false;
						break;
					}
				}
			}while(!valid);
			do{
				valid=true;
				cout<<"Enter Email: ";
				cin>>email;
				int at=email.find("@");
				int dot=email.find(".",at);
				if(at==string::npos || dot==string::npos || at==0 || at==email.length()-1 || dot==email.length()-1){
					cout<<RED<<"Incorrect Email! Email must have '@' and after '@' the '.' sign"<<RESET<<endl;
					valid=false;
					continue;
				}else{
					for(char ch:email){
						if(ch<=32 || ch>126){
							cout<<RED<<"Incorrect Email! Email cannot have characters other than alphabets, numbers, and special characters"<<RESET<<endl;
							valid=false;
							break;
						}
					}
				}	
			}while(!valid);
			do{
				valid=true;
				cout<<"Press 1 to Enter Password\nPress 2 to take Suggestion for Password"<<endl;
				cout<<"Enter your choice: ";
				cin>>choose;
				if(cin.fail()){
					cin.clear();
					cin.ignore(1000,'\n');
					cout<<RED<<"Invalid Input!"<<RESET<<endl;
					valid=false;
					continue;
				}
				switch(choose){
					case 1:{
						do{
						    valid=true;
						    cout<<"Enter Password: ";
						    password = getMaskedPassword();
						    bool hasDigit=false;
						    bool hasUpper=false;
						    bool hasLower=false;
						    bool hasSpecial=false;
						    for(char ch:password){
						        int ascii=int(ch);
						        if(ascii<33 || ascii>126){
						            cout<<RED<<"Incorrect Password! Password cannot have invalid characters"<<RESET<<endl;
						            valid=false;
						            break;
						        }
						        if(ascii >= 48 && ascii <= 57){  
									hasDigit=true;
								}else if(ascii>=65 && ascii<=90){
									hasUpper = true;
								}else if(ascii >= 97 && ascii <= 122){
									hasLower = true;     
								}else if((ascii >= 33 && ascii <= 47) ||
						                (ascii >= 58 && ascii <= 64) ||
						                (ascii >= 91 && ascii <= 96) ||
						                (ascii >= 123 && ascii <= 126)){
						                hasSpecial = true;
								} 
						    }
						    if(valid){
						        if(!hasDigit){
						            cout<<RED<<"Password must contain at least one number!"<<RESET<<endl;
						            valid=false;
						        }
						        if(!hasUpper){
						            cout<<RED<<"Password must contain at least one uppercase letter!"<<RESET<<endl;
						            valid=false;
						        }
						        if(!hasLower){
						            cout<<RED<<"Password must contain at least one lowercase letter!"<<RESET<<endl;
						            valid=false;
						        }
						        if(!hasSpecial){
						            cout<<RED<<"Password must contain at least one special character!"<<RESET<<endl;
						            valid=false;
						        }
						    }
						    if(valid){
						        strength=CheckPasswordStrength(password);
						        cout<<"Password strength status: "<<strength<<endl;
						    }
						
						}while(!valid);
						break;
					}
					case 2:{
						string suggestion;
						cout<<"Do you want a suggestion for password?"<<endl;
						cout<<"Enter Yes/No: ";
						cin>>suggestion;
						if(suggestion=="Yes" || suggestion=="yes"){
							srand(time(0));
							int passwordLength;
							cout<<"Enter desired length: ";
							cin>>passwordLength;
							password=GeneratePassword(passwordLength);
							strength=CheckPasswordStrength(password);
							cout<<"Password strength status: "<<strength<<endl;
						}else{
							cout<<"No suggestion taken!"<<endl;
							valid=false;
						}
						break;
					}
					default:
						cout<<RED<<"Invalid Choice!"<<RESET<<endl;
						valid=false;
						break;
					}
				}while(!valid);
			
			ofstream file(filename2,ios::app);
			ifstream checkFile(filename2);
			bool isEmpty=checkFile.peek()==EOF;
			checkFile.close();
	        if (!file.is_open()){
		       cout<<RED<<"Error creating signup file!"<<RESET<<endl;
		       return false;
	        }
	        if(isEmpty){
	        	file<<setw(20)<<left<<"First_Name"<<setw(20)<<left<<"Last_Name"<<setw(25)<<left<<"Username"
				<<setw(35)<<left<<"Email_Address"<<setw(25)<<left<<"Password"<<endl;
			}
			file<<setw(20)<<left<<firstName<<setw(20)<<left<<lastName<<setw(25)<<left<<username
				<<setw(35)<<left<<email<<setw(25)<<left<<password<<endl;
	        file.close();
	        cout<<GREEN<<"Signup Successful!"<<RESET<<endl;
			return true;
		}
		string GeneratePassword(int length){
			string characters="abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+-/*\\|{}[],.<>?;'':\"`~";
			string password="";
			for(int i=0;i<length;i++){
				password+=characters[rand()%characters.length()];
			}
			cout<<"Password: "<<password<<endl;
			return password;
		}
		string CheckPasswordStrength(const string &password){
			int length=password.length();
			bool hasUpperCase=false, hasLowerCase=false, hasDigit=false, hasSpecialChar=false;
			for(char ch:password){
				if(isupper(ch)){
					hasUpperCase=true;
				}else if(islower(ch)){
					hasLowerCase=true;
				}else if(isdigit(ch)){
					hasDigit=true;
				}else if(ispunct(ch)){
					hasSpecialChar=true;
				}
			}
			if(password.length()>=4 && password.length()<=8){
				if(length && hasDigit){
					return string(RED) + "Password is very weak!" + string(RESET);
				}
			}else if(password.length()>=6 && password.length()<=10){
				if(length && hasLowerCase && hasUpperCase){
					return string(YELLOW) + "Password is weak!" + string(RESET);
				}
			}else if(password.length()>=8 && password.length()<=12){
				if(length && hasDigit && hasLowerCase){
					return "Password is moderate!";
				}
			}else if(password.length()>=8 && password.length()<=14){
				if(length && hasDigit && hasLowerCase && hasUpperCase){
						return string(GREEN) + "Password is strong!" + string(RESET);
				}
			}else if(password.length()>=10 && password.length()<=16){
				if(length && hasDigit && hasLowerCase && hasUpperCase && hasSpecialChar){
					return string(BOLD) + string(GREEN) + "Password is very strong!" + string(RESET);
				}
			}
			return string(RED)+"Password strength is extremely weak!"+string(RESET);
		}
		string getMaskedPassword(){
		    string password;
		    char ch;
		    while((ch=_getch())!='\r'){ 
		        if(ch=='\b'){
		            if(!password.empty()){
		                password.pop_back();
		                cout<<"\b \b";
		            }
		        }else if(isprint(ch)){
		            password+=ch;
		            cout<<'*';
		        }
		    }
		    cout<<endl;
		    return password;
		}


};

class Book{
	private:
		int bookID;
		string title;
		string author;
		string genre;
		string publisher;
		string publicationDate;
		string isbn;
		string language;
		string edition;
		int numberofPages;
		string shelfLocation;
		int accessNumber;
		string availabilityStatus;
		string bindingType;
		string bookCondition;
		string keywords;
		string summary;
		string classification;
	public:
		Book(){
			bookID=0;
			title="";
			author="";
			genre="";
			publisher="";
			publicationDate="";
			isbn="";
			language="";
			edition="";
			numberofPages=0;
			shelfLocation="";
			accessNumber=0;
			availabilityStatus="";
			bindingType="";
			bookCondition="";
			keywords="";
			summary="";
			classification="";
		}
//		setters
		void setBookID(int &id){ 
			bookID=id; 
		}
	    void setTitle(string &t){ 
			title=t; 
		}
	    void setAuthor(string &a){ 
			author=a; 
		}
	    void setGenre(string &g){ 
			genre=g; 
		}
	    void setPublisher(string &p){ 
			publisher=p; 
		}
	    void setPublicationDate(string &pd){ 
			publicationDate=pd; 
		}
	    void setISBN(string &i){ 
			isbn=i;
		}
	    void setLanguage(string &l){ 
			language=l; 
		}
	    void setEdition(string &e){ 
			edition=e; 
		}
	    void setNumberofPages(int &p){ 
			numberofPages=p; 
		}
		void setShelfLocation(string &sl){
			shelfLocation=sl;
		}
		void setAccessNumber(int &an){
			accessNumber=an;
		}
		void setAvailabilityStatus(string &as){
			availabilityStatus=as;
		}
		void setBindingType(string &bt){
			bindingType=bt;
		}
		void setBookCondition(string &bc){
			bookCondition=bc;
		}
		void setKeyword(string &k){
			keywords=k;
		}
		void setSummary(string &s){
			summary=s;
		}
		void setClassification(string &c){
			classification=c;
		}
		
//		getters
	    int getBookID()const{ 
			return bookID; 
		}
	    string getTitle()const{ 
			return title; 
		}
	    string getAuthor()const{ 
			return author; 
		}
	    string getGenre()const{ 
			return genre; 
		}
	    string getPublisher()const{ 
			return publisher; 
		}
	    string getPublicationDate()const{ 
			return publicationDate; 
		}
	    string getISBN()const{ 
			return isbn; 
		}
	    string getLanguage()const{ 
			return language; 
		}
	    string getEdition()const{ 
			return edition;
		}
	    int getNumberofPages()const{ 
			return numberofPages; 
		}
		string getShelfLocation()const{
		    return shelfLocation;
		}
		int getAccessNumber()const{
		    return accessNumber;
		}
		string getAvailabilityStatus()const{
		    return availabilityStatus;
		}
		string getBindingType()const{
		    return bindingType;
		}
		string getBookCondition(){
			return bookCondition;
		}
		string getKeyword()const{
		    return keywords;
		}
		string getSummary()const{
		    return summary;
		}
		string getClassification()const{
		    return classification;
		}

};

class Librarian : public LoginManager{
	private:
		Book *books;
		int size;
	public:
		Librarian(){
			size=0;
			books=nullptr;
		}
		
		int GenerateToken(){
			return rand()%(1000-1+1)+1;
		}
		void setBookSize(int s){
			if(books!=nullptr){
				delete []books;
			}
			size=s;
			books=new Book[size];
		}
		void loginUser(){
			string userChoice;
			login(&userChoice);
		}
		void InputBooks(){
			int bookID;
			string title;
			string author;
			string genre;
			string publisher;
			string publicationDate;
			string isbn;
			string language;
			string edition;
			int numberofPages;
			string shelfLocation;
			int accessNumber;
			string availabilityStatus;
			string bindingType;
			string bookCondition;
			string keywords;
			string summary;
			string classification;
			bool valid;
			do{
				cout<<BOLD<<CYAN<<"Enter number of books to add in the Library: "<<RESET;
				cin>>size;	
				if(cin.fail() || size<=0){
					cout<<RED<<"Invalid Input! Please enter a positive number"<<RESET<<endl;
					cin.clear();
					cin.ignore(1000,'\n');
				}else{
					valid=true;
				}
			}while(!valid);
			setBookSize(size);
			for(int i=0;i<size;i++){
				system("cls");
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Book ID: "<<RESET;
					cin>>bookID;
					if(cin.fail() || bookID<=0){
						cout<<RED<<"Invalid Book ID!"<<RESET<<endl;
						cin.clear();
						cin.ignore(1000,'\n');
						valid=false;
						continue;
					}else{
						books[i].setBookID(bookID);
						valid=true;
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Access of Book: "<<RESET;
					cin>>accessNumber;
					if(cin.fail() || accessNumber<=0){
						cout<<RED<<"Invalid Access Number!"<<RESET<<endl;
						cin.clear();
						cin.ignore(1000,'\n');
						valid=false;
					}else{
						books[i].setAccessNumber(accessNumber);
						valid=true;
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter number of pages: "<<RESET;
					cin>>numberofPages;
					if(cin.fail() || numberofPages<=0){
						cout<<RED<<"Invalid number of pages!"<<RESET<<endl;
						cin.clear();
						cin.ignore(1000,'\n');
						valid=false;
					}else{
						books[i].setNumberofPages(numberofPages);
						valid=true;
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Title of Book: "<<RESET;
					cin.ignore();
					getline(cin,title);
					if(title.empty()){
						cout<<RED<<"Title of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:title){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || (ch>=48 && ch<=57) || ch==32)){
							cout<<RED<<"Invalid Title of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setTitle(title);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Author Name of Book: "<<RESET;
					getline(cin,author);
					if(author.empty()){
						cout<<RED<<"Author Name cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:author){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || ch==32)){
							cout<<RED<<"Invalid Author Name of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setAuthor(author);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Genre of Book: "<<RESET;
					getline(cin,genre);
					if(genre.empty()){
						cout<<RED<<"Genre of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:genre){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || ch==32)){
							cout<<RED<<"Invalid Genre of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setGenre(genre);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Publisher Name of Book: "<<RESET;
					getline(cin,publisher);
					if(publisher.empty()){
						cout<<RED<<"Name of Publisher of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:publisher){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || ch==32)){
							cout<<RED<<"Invalid Name of Publisher of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setPublisher(publisher);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Publication Date of Book: "<<RESET;
					getline(cin,publicationDate);
					if(publicationDate.empty()){
						cout<<RED<<"Publication Date of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:publicationDate){
						if(!((ch>=48 && ch<=57) || ch==47 || ch==45)){
							cout<<RED<<"Invalid Publication Date of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setPublicationDate(publicationDate);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter ISBN of Book: "<<RESET;
					getline(cin,isbn);
					if(isbn.empty()){
						cout<<RED<<"ISBN of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:isbn){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || (ch>=48 && ch<=57)|| ch==32)){
							cout<<RED<<"Invalid ISBN of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setISBN(isbn);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Language of Book: "<<RESET;
					getline(cin,language);
					if(language.empty()){
						cout<<RED<<"Language of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:language){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122))){
							cout<<RED<<"Invalid Language of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setLanguage(language);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Edition of Book: "<<RESET;
					getline(cin,edition);
					if(edition.empty()){
						cout<<RED<<"Edition of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:edition){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || (ch>=48 && ch<=57)|| ch==32)){
							cout<<RED<<"Invalid Edition of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setEdition(edition);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Shelf Location of Book: "<<RESET;
					getline(cin,shelfLocation);
					if(shelfLocation.empty()){
						cout<<RED<<"Shelf Location of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:shelfLocation){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || (ch>=48 && ch<=57)|| ch==32)){
							cout<<RED<<"Invalid Shelf Location of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setShelfLocation(shelfLocation);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Binding Type of Book: "<<RESET;
					getline(cin,bindingType);
					if(bindingType.empty()){
						cout<<RED<<"Binding Type of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:bindingType){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || ch==32)){
							cout<<RED<<"Invalid Binding Type of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setBindingType(bindingType);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Book Condition: "<<RESET;
					getline(cin,bookCondition);
					if(bookCondition.empty()){
						cout<<RED<<"Book Condition cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:bookCondition){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122) || ch==32)){
							cout<<RED<<"Invalid Book Condition!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setBookCondition(bookCondition);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Keywords of Book: "<<RESET;
					getline(cin,keywords);
					if(keywords.empty()){
						cout<<RED<<"Keywords of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:keywords){
						if(!(ch>=32 && ch<=126)){
							cout<<RED<<"Invalid Keywords of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setKeyword(keywords);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Summary of Book: "<<RESET;
					getline(cin,summary);
					if(summary.empty()){
						cout<<RED<<"Summary of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:summary){
						if(!(ch>=32 && ch<=126)){
							cout<<RED<<"Invalid Summary of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setSummary(summary);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Classification of Book: "<<RESET;
					getline(cin,classification);
					if(classification.empty()){
						cout<<RED<<"Classification of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:classification){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122))){
							cout<<RED<<"Invalid Classification of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setClassification(classification);
					}
				}while(!valid);
				do{
					valid=true;
					cout<<BOLD<<CYAN<<"Enter Availability Status of Book: "<<RESET;
					getline(cin,availabilityStatus);
					if(availabilityStatus.empty()){
						cout<<RED<<"Availability Status of Book cannot be Empty!"<<RESET<<endl;
						valid=false;
						continue;
					}
					for(char ch:availabilityStatus){
						if(!((ch>=65 && ch<=90) || (ch>=97 && ch<=122))){
							cout<<RED<<"Invalid Availability Status of Book!"<<RESET<<endl;
							valid=false;
							break;
						}
					}
					if(valid){
						books[i].setAvailabilityStatus(availabilityStatus);
					}
				}while(!valid);
			}
			Sleep(2000);
		}
		void AddBook(){
			InputBooks();
		}
		
		void ProcessBorrowRequests(){
			string availabilityStatusIn, line;
			int choice, id;
			bool valid;
			while(true){
		        cout<<BOLD<<CYAN<<"Do you want to return a book?"<<RESET<<endl;
		        cout<<BOLD<<CYAN<<"Press 1. for Yes"<<RESET<<endl;
		        cout<<BOLD<<CYAN<<"Press 2. for No"<<RESET<<endl;
				cout<<BOLD<<CYAN<<"Enter your choice: "<<RESET;
				cin>>choice;
		        if(cin.fail() || (choice!=1 && choice!=2)){
		            cin.clear();
		            cin.ignore(1000,'\n');
		            cout<<RED<<"Invalid choice! Please enter 1 or 2"<<RESET<<endl;
		        }else if(choice==2){
		            cout<<GREEN<<"Returning to main menu..."<<RESET<<endl;
		            return;
		        }else{
		            break;
		        }
		    }
		    ifstream request;
			request.open("Borrow_requests.txt");
		    if(!request){
		        cerr<<RED<<"No borrow requests found"<<RESET<<endl;
		        return;
		    }
		    if(request.peek()==ifstream::traits_type::eof()){
		    	cerr<<RED<<"No borrow requests found (file is empty)"<<RESET<<endl;
		    	return;
			}
			do{
			    valid=true;
			    cout<<GREEN<<"Enter Book ID from the file: "<<RESET;
			    cin>>id;
			    if(cin.fail() || id<=0){
			        cin.clear(); 
			        cin.ignore(1000,'\n');
			        cout<<RED<<"Invalid Input! Please enter a positive number"<<RESET<<endl;
			        valid=false;
			        continue;
			    }
			}while(!valid);
			while(getline(request, line)){
				cout<<YELLOW<<line<<RESET<<endl;
				int bookID, numberOfPages, accessNumber;
    			string title, author, genre, publisher, publicationDate, isbn, language, edition, shelfLocation, availabilityStatus, bindingType, 
				bookCondition, keywords, summary, classification;
				istringstream iss(line);
				iss>>bookID>>title>>author>>genre>>publisher>>publicationDate>>isbn>>language>>edition>>shelfLocation>>availabilityStatus
				>>bindingType>>bookCondition>>keywords>>summary>>numberOfPages>>accessNumber>>classification;
				if(bookID==id){
					if(availabilityStatus=="Available" || availabilityStatus=="available"){
						do{
		                	valid=true;
		                	cout<<BOLD<<"Enter Availability Status (Borrowed): "<<RESET;
			            	cin>>availabilityStatusIn;
			            	if(!(availabilityStatusIn=="Borrowed" || availabilityStatusIn=="borrowed")){
			        		cout<<RED<<"Invalid Input! Please enter 'Borrowed'"<<RESET<<endl;
							valid=false;
							break;
							}else{
								books->setAvailabilityStatus(availabilityStatus);
							}
						}while(!valid);
					}
				}
				cout<<GREEN<<"Working on Request..."<<RESET<<endl;
			}
			request.close();
		}
		void ProcessReturnRequests(){
			string availabilityStatusIn, line;
			int choice, id;
			bool valid;
			while(true){
		        cout<<BOLD<<CYAN<<"Do you want to return a book?"<<RESET<<endl;
		        cout<<BOLD<<CYAN<<"Press 1. for Yes"<<RESET<<endl;
		        cout<<BOLD<<CYAN<<"Press 2. for No"<<RESET<<endl;
				cout<<BOLD<<CYAN<<"Enter your choice: "<<RESET;
				cin>>choice;
		        if(cin.fail() || (choice!=1 && choice!=2)){
		            cin.clear();
		            cin.ignore(1000,'\n');
		            cout<<RED<<"Invalid choice! Please enter 1 or 2"<<RESET<<endl;
		        }else if(choice==2){
		            cout<<GREEN<<"Returning to main menu..."<<RESET<<endl;
		            return;
		        }else{
		            break;
		        }
		    }
		    ifstream request;
			request.open("Return_requests.txt");
		    if(!request){
		        cerr<<RED<<"No borrow requests found"<<RESET<<endl;
		        return;
		    }
		    if(request.peek()==ifstream::traits_type::eof()){
		    	cerr<<RED<<"No borrow requests found (file is empty)"<<RESET<<endl;
		    	return;
			}
			do{
			    valid=true;
			    cout<<GREEN<<"Enter Book ID from the file: "<<RESET;
			    cin>>id;
			    if(cin.fail() || id<=0){
			        cin.clear(); 
			        cin.ignore(1000,'\n');
			        cout<<RED<<"Invalid Input! Please enter a positive number"<<RESET<<endl;
			        valid=false;
			        continue;
			    }
			}while(!valid);
			while(getline(request, line)){
				cout<<YELLOW<<line<<RESET<<endl;
				int bookID, numberOfPages, accessNumber;
    			string title, author, genre, publisher, publicationDate, isbn, language, edition, shelfLocation, availabilityStatus, bindingType, 
				bookCondition, keywords, summary, classification;
				istringstream iss(line);
				iss>>bookID>>title>>author>>genre>>publisher>>publicationDate>>isbn>>language>>edition>>shelfLocation>>availabilityStatus
				>>bindingType>>bookCondition>>keywords>>summary>>numberOfPages>>accessNumber>>classification;
				if(bookID==id){
					if(availabilityStatus=="Borrowed" || availabilityStatus=="borrowed"){
						do{
		                	valid=true;
		                	cout<<BOLD<<"Enter Availability Status (Borrowed): "<<RESET;
			            	cin>>availabilityStatusIn;
			            	if(!(availabilityStatusIn=="Borrowed" || availabilityStatusIn=="borrowed")){
			        		cout<<RED<<"Invalid Input! Please enter 'Available'"<<RESET<<endl;
							valid=false;
							break;
							}else{
								books->setAvailabilityStatus(availabilityStatus);
							}
						}while(!valid);
					}
				}
				cout<<GREEN<<"Book Returned Successfully!"<<RESET<<endl;
			}
			request.close();
		}
		void CalculateFine(){
			double amount=20;
			bool valid;
			ifstream request1;
			request1.open("Borrow_requests.txt");
			if(!request1){
				cerr<<RED<<"ERROR opening file!"<<RESET<<endl;
			}
			string line1;
			while(getline(request1, line1)){
				cout<<YELLOW<<line1<<RESET<<endl;
			}
			request1.close();
			ifstream request2;
			request2.open("Return_requests.txt");
			if(!request2){
				cerr<<RED<<"ERROR opening file!"<<RESET<<endl;
			}
			string line2;
			while(getline(request2, line2)){
				cout<<YELLOW<<line2<<RESET<<endl;
			}
			request2.close();
			string username;
			double borrowIn, returnIn;
			do{
				valid=true;
				cout<<BOLD<<"Enter Username: "<<RESET;
				cin>>username;
				for(char ch:username){
					if(!((ch>=48 && ch<=57) || (ch>=65 && ch<=90) || (ch>=97 && ch<=122))){
						cout<<RED<<"Invalid Input! Username must have Uppercase and Lowercase alphabets and numbers"<<RESET<<endl;
						valid=false;
						break;
					}
				}
			}while(!valid);
			while(valid=true){
				cout<<BOLD<<"Enter Borrow Date: "<<RESET;
				cin>>borrowIn;
				if(cin.fail()){
					cin.clear();
					cin.ignore(1000,'\n');
					cout<<RED<<"Invalid input! Please enter a number"<<RESET<<endl;
				}else if(borrowIn<0){
					cin.ignore(1000,'\n');
					cout<<RED<<"Negative numbers are not allowed!"<<RESET<<endl;
				}else{
					cin.ignore(1000,'\n');
					break;
				}
			}
			while(valid=true){
				cout<<BOLD<<"Enter Return Date: "<<RESET;
				cin>>returnIn;
				if(cin.fail()){
					cin.clear();
					cin.ignore(1000,'\n');
					cout<<RED<<"Invalid input! Please enter a number"<<RESET<<endl;
				}else if(returnIn<0){
					cin.ignore(1000,'\n');
					cout<<RED<<"Negative numbers are not allowed!"<<RESET<<endl;
				}else{
					cin.ignore(1000,'\n');
					break;
				}
			}
			int overDueDays;
			while(valid=true){
				cout<<BOLD<<"Enter Days after due Date: "<<RESET;
				cin>>overDueDays;
				if(cin.fail()){
					cin.clear();
					cin.ignore(1000,'\n');
					cout<<RED<<"Invalid input! Please enter a number"<<RESET<<endl;
				}else if(overDueDays<0){
					cin.ignore(1000,'\n');
					cout<<RED<<"Negative numbers are not allowed!"<<RESET<<endl;
				}else{
					cin.ignore(1000,'\n');
					break;
				}
			}
			if(overDueDays>30){
		        cout<<RED<<"Membership Cancelled due to delay of more than 30 days!"<<RESET<<endl;
		        return;
		    }
		    double fineAmount=amount;
	    	if(overDueDays==0){
	    		cout<<GREEN<<"No Fine"<<RESET<<endl;
			}else{
				fineAmount*=overDueDays;
				cout<<GREEN<<"Fine is: "<<fineAmount<<RESET<<endl;
			}
			cout<<GREEN<<"Total Fine after "<<overDueDays<<" overdue days: "<<fineAmount<<RESET<<endl;
			SaveFineToFile(username, overDueDays, fineAmount);
		}
		void SaveFineToFile(string &username, int overdueDays, double fineAmount){
		    ofstream file;
			file.open("Fine_Log.txt", ios::app); 
		    if(!file){
		        cerr<<RED<<"ERROR: Could not open Fine_Log.txt for writing."<<RESET<<endl;
		        return;
		    }
		    file<<"Member: "<<username<<", Overdue Days: "<<overdueDays <<", Fine: "<<fixed<<fineAmount<<endl;
		    file.close();
		    cout<<GREEN<<"Fine details saved to Fine_Log.txt"<<RESET<<endl;
		}
		void SaveBooksToFile(){
			bool valid;
			ofstream file("Library_Books.txt",ios::app);
			ifstream checkFile("Library_Books.txt");
			bool isEmpty=checkFile.peek()==EOF;
			checkFile.close();
	        if (!file.is_open()){
		       cout<<RED<<"Error creating Book file!"<<RESET<<endl;
		       valid=false;
	        }
	        if(isEmpty){
	        	file<<setw(20)<<left<<"Book_ID"<<setw(20)<<left<<"Title"<<setw(20)<<left<<"Author"<<setw(20)<<left<<"Publisher"
				<<setw(20)<<left<<"Publication_Date"<<setw(20)<<left<<"ISBN"<<setw(20)<<left<<"Languguage"<<setw(20)<<left<<"Edition"
				<<setw(20)<<left<<"Number_of_Pages"<<setw(20)<<left<<"Shelf_Location"<<setw(20)<<left<<"Access_Number"<<setw(20)<<left<<"Availability_Status"
				<<setw(20)<<left<<"Binding_Type"<<setw(20)<<left<<"Book_Condition"<<setw(20)<<left<<"Keywords"<<setw(20)<<left<<"Summary"
				<<setw(20)<<left<<"Classification"<<endl;
			}
			for(int i=0;i<size;++i){
		    file<<setw(20)<<left<<books[i].getBookID()
		        <<setw(20)<<left<<books[i].getTitle()
		        <<setw(20)<<left<<books[i].getAuthor()
		        <<setw(20)<<left<<books[i].getGenre()
		        <<setw(20)<<left<<books[i].getPublisher()
		        <<setw(20)<<left<<books[i].getPublicationDate()
		        <<setw(20)<<left<<books[i].getISBN()
		        <<setw(20)<<left<<books[i].getLanguage()
		        <<setw(20)<<left<<books[i].getEdition()
		        <<setw(20)<<left<<books[i].getNumberofPages()
		        <<setw(20)<<left<<books[i].getShelfLocation()
		        <<setw(20)<<left<<books[i].getAccessNumber()
		        <<setw(20)<<left<<books[i].getAvailabilityStatus()
		        <<setw(20)<<left<<books[i].getBindingType()
		        <<setw(20)<<left<<books[i].getBookCondition()
		        <<setw(20)<<left<<books[i].getKeyword()
		        <<setw(20)<<left<<books[i].getSummary()
		        <<setw(20)<<left<<books[i].getClassification()
		        <<endl;
			}
	        file.close();
	        cout<<GREEN<<"Data Entered Successful!"<<RESET<<endl;
			valid=true;
		}
		 
};

class Member : public LoginManager{
	private:
		Book *books;
		int size;
	public:
		Member(){
			size=0;
			books=nullptr;
		}
		
		void loginUser(){
			string userChoice;
			login(&userChoice);
		}
		void RequestBorrowBook(string bookID, const string &memberName){
		    ofstream requestFile("Borrow_requests.txt", ios::app);
		    if(!requestFile){
		        cerr<<RED<<"Error opening Borrow_requests.txt"<<RESET<<endl;
		        return;
		    }
		    time_t now=time(0);
		    char *dt=ctime(&now);
		    dt[strcspn(dt,"\n")]=0;  
		    requestFile<<bookID<<'|'<<memberName<<'|'<<dt <<'\n';
		    requestFile.close();
		    cout<<GREEN<<"Borrow request for Book ID "<<bookID<<" submitted by "<<memberName<<" at "<<dt<<RESET<<endl;
		}
		void BorrowBookInput(){
		    string bookID,username;
		    int choice;
		    bool valid;
		    while(true){
		        cout<<BOLD<<CYAN<<"Do you want to return a book?"<<RESET<<endl;
		        cout<<BOLD<<CYAN<<"Press 1. for Yes"<<RESET<<endl;
		        cout<<BOLD<<CYAN<<"Press 2. for No"<<RESET<<endl;
				cout<<BOLD<<CYAN<<"Enter your choice: "<<RESET;
				cin>>choice;
		        if(cin.fail() || (choice!=1 && choice!=2)){
		            cin.clear();
		            cin.ignore(1000,'\n');
		            cout<<RED<<"Invalid choice! Please enter 1 or 2"<<RESET<<endl;
		        }else if(choice==2){
		            cout<<GREEN<<"Returning to main menu..."<<RESET<<endl;
		            return;
		        }else{
		            break;
		        }
		    }
		    do{
		    	valid=true;
		    	cout<<BOLD<<CYAN<<"Enter your name: "<<RESET;
			    cin>>username;
			    for(char ch:username){
			    	if(!((ch>=33 && ch<=63) || (ch>=65 && ch<=126))){
			    		cout<<RED<<"Invalid Input!"<<RESET<<endl;
			    		valid=false;
			    		break;
					}
				}
				bool found=false;
        		string line;
				for (const string &filename:{"Member_Login.txt", "Admin_Login.txt"}){
		            ifstream file(filename);
		            if(!file.is_open()){
		            	continue;
					} 
		            getline(file, line); 
		            while(getline(file, line)){
		                istringstream iss(line);
		                string firstName, lastName, fileUsername, email, filePassword;
		                iss>>firstName>>lastName>>fileUsername>>email>>filePassword;
		                if(fileUsername==username){
		                    cout<<GREEN<<"Username Matched in "<<filename<<"!"<<RESET<<endl;
		                    found=true;
		                    break;
		                }
		            }
		            file.close();
		            if(found){
		            	break;
					} 
		        }
		        if(!found){
		            cout<<RED<<"Invalid Username!"<<RESET<<endl;
		            valid=false;
		        }
		    }while(!valid);
			do{
			    cout<<BOLD<<CYAN<<"Enter Book ID to borrow: "<<RESET;
			    cin>>bookID;
			    valid=true;
			    for(char ch:bookID){
			    	if(!(ch>=48 && ch<=57)){
			    		cout<<RED<<"Invalid Input!"<<RESET<<endl;
			    		valid=false;
			    		break;
					}
				}	
			}while(!valid);
		    RequestBorrowBook(bookID, username);
		}
		void RequestReturnBook(string bookID, const string &memberName){
		    ofstream returnFile("Return_requests.txt", ios::app);
		    if(!returnFile){
		        cerr<<RED<<"Error opening Return_requests.txt"<<RESET<<endl;
		        return;
		    }
		
		    time_t now=time(0);
		    char *dt=ctime(&now);
		    dt[strcspn(dt,"\n")]=0;
		    returnFile<<bookID<<'|'<<memberName<<'|'<<dt<<'\n';
		    returnFile.close();
		    cout<<GREEN<<"Return request for Book ID "<<bookID<<" submitted by "<<memberName<<" at "<<dt<<RESET<<endl;
		}
		void ReturnBookInput(){
		    string bookID, username;
		    int choice;
		    bool valid;
		    while(true){
		        cout<<BOLD<<CYAN<<"Do you want to return a book?"<<RESET<<endl;
		        cout<<BOLD<<CYAN<<"Press 1. for Yes"<<RESET<<endl;
		        cout<<BOLD<<CYAN<<"Press 2. for No"<<RESET<<endl;
				cout<<BOLD<<CYAN<<"Enter your choice: "<<RESET;
				cin>>choice;
		        if(cin.fail() || (choice!=1 && choice!=2)){
		            cin.clear();
		            cin.ignore(1000,'\n');
		            cout<<RED<<"Invalid choice! Please enter 1 or 2"<<RESET<<endl;
		        }else if(choice==2){
		            cout<<GREEN<<"Returning to main menu..."<<RESET<<endl;
		            return;
		        }else{
		            break;
		        }
		    }
		    do{
		    	valid=true;
		    	cout<<BOLD<<CYAN<<"Enter your name: "<<RESET;
			    cin>>username;
			    for(char ch:username){
			    	if(!((ch>=33 && ch<=63) || (ch>=65 && ch<=126))){
			    		cout<<RED<<"Invalid Input!"<<RESET<<endl;
			    		valid=false;
			    		break;
					}
				}
				bool found=false;
        		string line;
				for (const string &filename:{"Member_Login.txt", "Admin_Login.txt"}){
		            ifstream file(filename);
		            if(!file.is_open()){
		            	continue;
					} 
		            getline(file, line); 
		            while(getline(file, line)){
		                istringstream iss(line);
		                string firstName, lastName, fileUsername, email, filePassword;
		                iss>>firstName>>lastName>>fileUsername>>email>>filePassword;
		                if(fileUsername==username){
		                    cout<<GREEN<<"Username Matched in "<<filename<<"!"<<RESET<<endl;
		                    found=true;
		                    break;
		                }
		            }
		            file.close();
		            if(found){
		            	break;
					} 
		        }
		        if(!found){
		            cout<<RED<<"Invalid Username!"<<RESET<<endl;
		            valid=false;
		        }
		    }while(!valid);
			do{
			    cout<<BOLD<<CYAN<<"Enter Book ID to return: "<<RESET;
			    cin>>bookID;
			    valid=true;
			    for(char ch:bookID){
			    	if(!(ch>=48 && ch<=57)){
			    		cout<<RED<<"Invalid Input!"<<RESET<<endl;
			    		valid=false;
			    		break;
					}
				}	
			}while(!valid);
		    RequestReturnBook(bookID, username);
		}
		
};

class Library : public LoginManager{
	private:
		Book *books;
		int size;
		Librarian librarian;
		Member member;
	public:
		Library(){
			size=0;
			books=nullptr;
		}
		
		void setBookSize(int s){
			if(books!=nullptr){
				delete []books;
			}
			size=s;
			books=new Book[size];
		}
		
		void DisplayBooks(){
		    ifstream inFile;
		    inFile.open("Library_Books.txt");
		    if(!inFile){
		        cout<<RED<<"Error: Could not open Library_Books.txt!"<<RESET<<endl;
		        return;
		    }
		    size=0;
		    string temp;
		    cout<<GREEN<<"File opened Successfully"<<RESET<<endl;
		    cout<<BOLD<<BLUE<<"\n====Book Information====\n";

		    while(getline(inFile, temp)){
				cout<<YELLOW<<temp<<endl;
		    }
		    inFile.close();
		    int token = GenerateToken();
		    cout << BOLD << MAGENTA << "The Token for these books is: " << token << RESET << endl;
		}
		void Membership(){
		    string payment, name;
		    int choose, choice;
		    bool valid=true, exitLoop=false, membershipGranted=false;
		    while(!exitLoop){
		        do {
		            valid=true;
		            cout<<BOLD<<CYAN<<"Do you want membership?"<<RESET<<endl;
		            cout<<BOLD<<"Press 1 for Yes"<<RESET<<endl;
		            cout<<BOLD<<"Press 2 for No"<<RESET<<endl;
		            cout<<BOLD<<"Press 3 to Exit"<<RESET<<endl;
		            cout<<BOLD<<"Enter your choice: "<<RESET;
		            cin>>choose;
		            if (cin.fail() || choose<1 || choose>3) {
		                cin.clear();
		                cin.ignore(1000,'\n');
		                cout<<RED<<"Invalid input! Enter a number between 1 and 3"<<RESET<<endl;
		                valid=false;
		            }
		        }while(!valid);
		        switch(choose){
		            case 1:
		                do{
		                    valid=true;
		                    cout<<BOLD<<CYAN<<"Have you already logged in?"<<RESET<<endl;
		                    cout<<BOLD<<"Press 1 for Yes"<<RESET<<endl;
		                    cout<<BOLD<<"Press 2 for No"<<RESET<<endl;
		                    cout<<BOLD<<"Press 3 for Exit"<<RESET<<endl;
		                    cout<<BOLD<<"Enter your choice: "<<RESET;
		                    cin>>choice;
		                    if(cin.fail() || choice<1 || choice>3){
		                        cin.clear();
		                        cin.ignore(1000,'\n');
		                        cout<<RED<<"Invalid input! Enter a number between 1 and 3"<<RESET<<endl;
		                        valid=false;
		                        continue;
		                    }
		                    if (choice==1) {
		                        cout<<GREEN<<"You are already a Member of library"<<RESET<<endl;
		                        exitLoop=true;
		                    } else if(choice==2){
		                        cout<<BOLD<< MAGENTA
		                             <<"\n__________________________________________\n"
		                             <<"| Membership Fees            $50         |\n"
		                             <<"| Membership Duration        2 Months    |\n"
		                             <<"| Book Return Duration       30 days     |\n"
		                             <<"| Fine Rate                  $20 per_day |\n"
		                             <<"|__________________________________________|\n"
		                             <<RESET;
		                        do{
		                            valid=true;
		                            cout<<"\nEnter your name: ";
		                            cin>>name;
		                            for(char ch:name){
		                                if(!isalpha(ch)){
		                                    cout<<RED<<"Invalid name input! Only letters allowed"<<RESET<<endl;
		                                    valid=false;
		                                    break;
		                                }
		                            }
		                        }while(!valid);
		                        do{
		                            valid=true;
		                            cout<<"\nEnter payment amount: ";
		                            cin>>payment;
		                            for(char ch : payment){
		                                if(!isdigit(ch)){
		                                    cout<<RED<<"Invalid payment input! Only digits allowed"<<RESET<<endl;
		                                    valid=false;
		                                    break;
		                                }
		                            }
		                        }while(!valid);
		                        int amount=stoi(payment);
		                        if(amount>=50){
		                            cout<<GREEN<<"You are a Member of library!"<<RESET<<endl;
		                            membershipGranted = true;
		                        } else {
		                            cout << RED << "Insufficient payment! Membership not granted." << RESET << endl;
		                        }
		                        exitLoop=true;
		                    }else if(choice == 3){
		                        cout<<YELLOW<<"Exiting..."<<RESET<<endl;
		                        exitLoop=true;
		                    }
		                } while(!exitLoop);
		                break;
		            case 2:
		                cout<<YELLOW<<"You chose not to get a membership"<<RESET<<endl;
		                exitLoop=true;
		                break;
		            case 3:
		                cout<<YELLOW<<"Exiting..."<<RESET<<endl;
		                exitLoop=true;
		                break;
		        }
		    }
		
		    if(membershipGranted){
		        ofstream outFile;
				outFile.open("membership.txt", ios::app);
		        outFile<<"-----------------------------\n";
		        outFile<<"Username: "<<name<<endl;
		        outFile<<"Membership: Yes"<<endl;
		        outFile<<"Payment: $"<<payment<<endl;
		        outFile<<"Duration: 2 Months"<<endl;
		        outFile<<"-----------------------------\n";
		        outFile.close();
		    }
		}
		void SearchBook(){
			Catalog();
			string pattern,request;
			int field;
			bool valid;
			do{
				cout<<BOLD<<"Enter the attribute to search by:\n"<<RESET;
				cout<<"\t1. Title\n";
				cout<<"\t2. Author\n";
				cout<<"\t3. Genre\n";
				cout<<"\t4. Book ID\n";
				cout<<"\t5. Access Number\n";
				cout<<"\t6. Exit\n";
				cout<<BOLD<<"Enter your choice: "<<RESET;
				cin>>field;
				if(cin.fail() || field<1 || field>6){
				    cin.clear();
				    cin.ignore(1000,'\n');
				    cout<<RED<<"Please enter a valid number"<<RESET<<endl;
				}else if(field<=0){
					cin.ignore(1000,'\n');
					cout<<RED<<"Input cannot be negative!"<<RESET<<endl;
				}else if(field<1 || field>6){
					cin.ignore(1000,'\n');
	                cout<<RED<<"Choice out of range! Select between 1 and 6"<<RESET<<endl;
				}else{
					cin.ignore(1000,'\n');
					if(field==6){
						cout<<YELLOW<<"Exit..."<<RESET<<endl;
						return;
					}
					break;
				}
			}while(valid=true);
			do{
				cout<<BOLD<<CYAN<<"Enter number of books to search: "<<RESET;
				cin>>size;	
				if(cin.fail() || size<=0){
					cout<<RED<<"Invalid Input! Please enter a positive number"<<RESET<<endl;
					cin.clear();
					cin.ignore(1000,'\n');
					valid=false;
				}else{
					cin.ignore(1000,'\n');
					if(field==6){
						cout<<YELLOW<<"Exit..."<<RESET<<endl;
						return;
					}
					break;
				}
			}while(!valid);
			setBookSize(size);
			if(size==0 || books==nullptr){
				cout<<YELLOW<<"Book(s) not available in Catalog!"<<RESET<<endl;
				return;
			}
			cout<<BOLD<<"Enter search pattern: "<<RESET;
			getline(cin,pattern);
			regex reg(pattern, regex_constants::icase);
			valid=false;
			for (int i=0;i<size;++i){
			    string value;
			    switch(field){
			        case 1: value=books[i].getTitle(); break;
			        case 2: value=books[i].getAuthor(); break;
			        case 3: value=books[i].getGenre(); break;
			        case 4: value=to_string(books[i].getBookID()); break;
			    	case 5: value=to_string(books[i].getAccessNumber()); break;
		        }
				if(regex_search(value, reg)){
			        valid=true;
			        cout<<GREEN<<"Book Found!"<<RESET<<endl;
			        DisplayBooks();
					break;
				}
		    }
		    if(!valid){
		    	cout<<RED<<"No books matched your search!"<<RESET<<endl;
		    }
		}
		void Catalog(){
			cout<<BOLD<<MAGENTA<<"Catalog of Books of Library!"<<RESET<<endl;
			DisplayBooks();
		}
		void RemoveBook(){
			int count=0;
			Catalog();
			string pattern,request;
			int field;
			bool valid;
			do{
				cout<<BOLD<<"Enter the attribute to search by:\n"<<RESET;
				cout<<"\t1. Title\n";
				cout<<"\t2. Author\n";
				cout<<"\t3. Genre\n";
				cout<<"\t4. Book ID\n";
				cout<<"\t5. Access Number\n";
				cout<<"\t6. Exit\n";
				cout<<BOLD<<"Enter your choice: "<<RESET;
				cin>>field;
				if(cin.fail() || field<1 || field>6){
				    cin.clear();
				    cin.ignore(1000,'\n');
				    cout<<RED<<"Please enter a valid number"<<RESET<<endl;
				}else if(field<=0){
					cin.ignore(1000,'\n');
					cout<<RED<<"Input cannot be negative!"<<RESET<<endl;
				}else if(field<1 || field>6){
					cin.ignore(1000,'\n');
	                cout<<RED<<"Choice out of range! Select between 1 and 6"<<RESET<<endl;
				}else{
					cin.ignore(1000,'\n');
					if(field==6){
						cout<<YELLOW<<"Exit..."<<RESET<<endl;
						return;
					}
					break;
				}
			}while(valid=true);
			do{
				cout<<BOLD<<CYAN<<"Enter number of books to search: "<<RESET;
				cin>>size;	
				if(cin.fail() || size<=0){
					cout<<RED<<"Invalid Input! Please enter a positive number"<<RESET<<endl;
					cin.clear();
					cin.ignore(1000,'\n');
					valid=false;
				}else{
					cin.ignore(1000,'\n');
					if(field==6){
						cout<<YELLOW<<"Exit..."<<RESET<<endl;
						return;
					}
					break;
				}
			}while(!valid);
			setBookSize(size);
			if(size==0 || books==nullptr){
				cout<<YELLOW<<"Book(s) not available in Catalog!"<<RESET<<endl;
				return;
			}
			cout<<BOLD<<"Enter search pattern: "<<RESET;
			getline(cin,pattern);
			regex reg(pattern, regex_constants::icase);
			valid=false;
			for (int i=0;i<size;++i){
			    string value;
			    switch(field){
			        case 1: value=books[i].getTitle(); break;
			        case 2: value=books[i].getAuthor(); break;
			        case 3: value=books[i].getGenre(); break;
			        case 4: value=to_string(books[i].getBookID()); break;
			    	case 5: value=to_string(books[i].getAccessNumber()); break;
		        }
				if(regex_search(value, reg)){
			        valid=true;
			        cout<<GREEN<<"Book Found!"<<RESET<<endl;
			        DisplayBooks();
					break;
				}
		    }
		    if(!valid){
		    	cout<<RED<<"No books matched your search!"<<RESET<<endl;
		    }
	        Book *newBooks=new Book[size-count];
	        for (int i=0,j=0;i<size;++i){
	            string value;
	        	switch(field){
			        case 1: value=books[i].getTitle(); break;
			        case 2: value=books[i].getAuthor(); break;
			        case 3: value=books[i].getGenre(); break;
			        case 4: value=to_string(books[i].getBookID()); break;
			    	case 5: value=to_string(books[i].getAccessNumber()); break;
		        } 
	            if(!regex_search(value,reg)){
	                newBooks[j++]=books[i];
	            }
	        }
	        delete []books;
	        books=newBooks;
	        size-=count;
	        cout<<GREEN<<count<<" Book(s) removed successfully!"<<RESET<<endl;
			
			ofstream file("Library.txt");
			if (!file) {
			    cout<<RED<<"Error opening file for writing!"<<RESET<<endl;
			    return;
			}
			for (int i=0;i<size;++i) {
		    file<<setw(20)<<left<<books[i].getBookID()
		        <<setw(20)<<left<<books[i].getTitle()
		        <<setw(20)<<left<<books[i].getAuthor()
		        <<setw(20)<<left<<books[i].getGenre()
		        <<setw(20)<<left<<books[i].getPublisher()
		        <<setw(20)<<left<<books[i].getPublicationDate()
		        <<setw(20)<<left<<books[i].getISBN()
		        <<setw(20)<<left<<books[i].getLanguage()
		        <<setw(20)<<left<<books[i].getEdition()
		        <<setw(20)<<left<<books[i].getNumberofPages()
		        <<setw(20)<<left<<books[i].getShelfLocation()
		        <<setw(20)<<left<<books[i].getAccessNumber()
		        <<setw(20)<<left<<books[i].getAvailabilityStatus()
		        <<setw(20)<<left<<books[i].getBindingType()
		        <<setw(20)<<left<<books[i].getBookCondition()
		        <<setw(20)<<left<<books[i].getKeyword()
		        <<setw(20)<<left<<books[i].getSummary()
		        <<setw(20)<<left<<books[i].getClassification()
		        <<endl;
			}
			file.close();
			cout<<GREEN<<"Changes saved to file successfully!"<<RESET<<endl;
		}
		int GenerateToken(){
			return rand()%(1000-1+1)+1;
		}
		
		void MainMenu(){
		    string userType;
		    bool valid;
		    do{
		    	valid=true;
		    	if(!login(&userType)){
		        	cout<<RED<<"Login failed"<<RESET<<endl;
		        	valid=false;
					break;
		    	}
			}while(!valid);
		    
		    int choice;
		    do{
		        system("cls");
		        cout<<BOLD<<BLUE<<"=========== LIBRARY MANAGEMENT SYSTEM ==========="<<RESET<<endl;
		        cout<<"Logged in as: "<<BOLD<<CYAN<<userType<<RESET<<endl;
		        if(userType=="Librarian" || userType=="librarian"){
		            cout<<BOLD<<GREEN<<"Press 1. Add Book\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 2. Remove Book\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 3. Display All Books\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 4. Search Book\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 5. Process Borrow Requests\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 6. Process Return Requests\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 7. Calculate Fine\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 0. Exit\n"<<RESET;
		            cout<<"Enter your choice: ";
		            cin>>choice;
		            switch(choice){
		                case 1: librarian.AddBook(); 
							librarian.SaveBooksToFile(); 
							break;
		                case 2: RemoveBook(); break;
		                case 3: DisplayBooks(); break;
		                case 4: SearchBook(); break;
		                case 5: librarian.ProcessBorrowRequests(); break;
		                case 6: librarian.ProcessReturnRequests(); break;
		                case 7: librarian.CalculateFine(); break;
		                case 0: cout<<YELLOW<<"Exiting..."<<RESET<<endl; break;
		                default: cout << RED << "Invalid choice!" << RESET << endl; break;
		            }
		        }else if(userType=="Member" || userType=="member"){
		            cout<<BOLD<<GREEN<<"Press 1. Search Book\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 2. Request to Borrow Book\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 3. Request to Return Book\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 4. Membership Info\n"<<RESET;
		            cout<<BOLD<<GREEN<<"Press 0. Exit\n"<<RESET;
		            cout<<"Enter your choice: ";
		            cin>>choice;
		            switch(choice){
		                case 1: SearchBook(); break;
		                case 2: member.BorrowBookInput(); break;
		                case 3: member.ReturnBookInput(); break;
		                case 4: Membership(); break;
		                case 0: cout<<YELLOW<<"Exiting..."<<RESET<<endl; break;
		                default: cout<<RED<<"Invalid choice!"<<RESET<<endl; break;
		            }
		        }else{
		            cout<<RED<<"Unknown user type"<<RESET<<endl;
		            break;
		        }
		        system("pause");
		    } while(choice!=0);
		}

				
		~Library(){
			delete []books;
		}
};

int main(){
	Library library;
	library.MainMenu();
	return 0;
}