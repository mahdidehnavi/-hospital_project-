#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>

using namespace std;

bool valid_Password(string password);
void Registration();
void information_Patient () ;
int  Blood_Pressure(int x);
void Emergency();
void children();
void mental() ;
void admin() ;
void visitor();
void donate_blood() ;
void use_blood();




int main()
{
    srand(static_cast<unsigned int>(time(0))) ;

    while(1)
    {
        int role;
        cout << " Please select your role in the system:" << endl ;
        cout << "1.Patient   2. Admin  3. Visitor" << endl ;
        cin >> role;

        if( role == 1)
        {
            Registration() ;
            break ;
        }

        else if (role == 2)
        {
            admin();
            break;
        }

        else if (role == 3)
        {
            visitor();
            break;
        }
        
    }

    return 0;
}






void visitor()
{
    Registration();
    time_t currentTime = time(0);
    tm* localTime = localtime(&currentTime);

    int hour = localTime->tm_hour ;
    if (hour > 9 && hour < 18)
    {
        cout << "write frist name and last name to oneline. "<<endl;
        string line15;
        getline(cin,line15);
        ifstream fin("Admission.txt",ios::in);
        if (!fin)
        {
          cout << "file not opened";
          return;  
        }
        string line16;
        bool oky = false ;
        while(getline(fin,line16))
        {
            if (line16.find(line15) != string::npos)
            {
                cout << "The patient name is  found in the Admission file" <<endl;
                cout << "you may visit the patint" <<endl;
                fin.close();
                oky = true ;
                break;

            }
        }

        if (oky)
        {
            return;
        }
        else 
        {
            cout << "The patient name is not found in the Admission file";
            fin.close();
            return;
        }    
    }
    else
    {
        cout << " Visiting time is outside the permitted hours (9:00 to 18:00)";
        return;
    }
    
}




void admin()
{
    Registration();
    while (true)
    {
        int choice;
        cout << "\nEnter the number\n";
        cout << "1. View admitted patients\n";
        cout << "2. View discharged patients\n";
        cout << "3. Add patient to Admission list\n";
        cout << "4. Add patient to Discharge list\n";
        cout << "5. Quit\n";

        cin >> choice;
        cin.ignore();  

        switch (choice)
        {

        case 1:
        {
            cout << "\nAdmitted Patients:\n";
            ifstream gin("Admission.txt");

            if (!gin)
            {
                cout << "File not opened\n";
                break;
            }

            string line;
            while (getline(gin, line))
            {
                cout << line << endl;
            }

            gin.close();
            break;
        }

        case 2:
        {
            cout << "\nDischarged Patients:\n";
            ifstream tin("Discharge.txt");

            if (!tin)
            {
                cout << "File not opened\n";
                break;
            }

            string line;
            while (getline(tin, line))
            {
                cout << line << endl;
            }

            tin.close();
            break;
        }

        case 3:
        {
            ofstream fout("Admission.txt", ios::app);

            if (!fout)
            {
                cout << "File not opened\n";
                break;
            }

            string name;
            cout << "Enter patient name: ";
            getline(cin, name);

            fout << name << endl;
            fout.close();

            cout << "Patient added successfully.\n";
            break;
        }

        case 4:
        {
            ofstream fout("Discharge.txt", ios::app);

            if (!fout)
            {
                cout << "File not opened\n";
                break;
            }

            string name;
            cout << "Enter patient name: ";
            getline(cin, name);

            fout << name << endl;
            fout.close();

            cout << "Patient added successfully.\n";
            break;
        }

        case 5:
        {
            cout << "Program ended.\n";
            return;  
        }

        default:
            cout << "wrong choice! . agane try \n";
        }
    }
}





bool valid_Password(string password)
{
    bool Condition1 = false ;
    bool Condition2 = false ;
    bool Condition3 = false ;

    if (password.length() < 8)
    {
        return false ;
    }

    for (int i = 0; i < password.length(); i++)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
        {
            Condition1 = true;
            break ;
        }
    }

    for (int j = 0; j < password.length(); j++)
    {
        if (password[j] >= 'a' && password[j] <= 'z')
        {
            Condition2 = true;
            break ;
        }
    }

    for (int k = 0; k < password.length(); k++)
    {
        if (password[k] >= '0' && password[k] <= '9' )
        {
            Condition3 = true;
            break ;
        }
    }


    if(Condition1 == true && Condition2 == true && Condition3 == true)
    {
        return true ;
    }
    else
    {
        return false ;
    }
    

    return false;
}




void Registration()
{
    string username ;
    string password ;
    string password1 ;
    string password2 ;
    while(1)
    {
        cout << "\n  Enter your choice (1/2): ";
        cout << "1. Sign Up 2. Login" << endl ;
        int choice;
        cin >> choice ;
        bool end = false ;

        switch (choice)
        {

        case 1:
         {
            cout << "\n--- Sign Up ---\n";
            cout << "Enter username:" ;
            cin.ignore() ;
            getline(cin,username) ;
            cout << "Enter password:";
            cin >> password;

                if (!valid_Password(password))
                {
                    cout << "Password is invalid!\n";
                    cout << "Password must be at least 8 characters and include:\n";
                    cout << "One uppercase letter\n";
                    cout << "One lowercase letter\n";
                    cout << "One digit\n";
                    break;
                } 
                
            ofstream fout("password.txt") ;
            if(!fout)
            {
                cout <<"File not opened" ; 
                return;
            }

            fout << password ;
            fout.close() ;
            cout << "sign up successful \n"; 


            cout << "\n--- Login ---\n";
            cout << "Enter password: ";
            cin >> password2;

            ifstream fin("password.txt") ;
            if(!fin)
            {
                cout <<"File not opened" ; 
                return;
            }
            fin >> password1 ;
            fin .close() ;

            if (password2 == password1)
            {
                cout << "Login successful\n";
                end = true ;
                break ;    
            }
            else
            {
                cout << "Login  un successful\n";
                break ;  
            }


            end = true ; 
            break; 

         }    

        case 2:
          {
            cout << "\n--- Login ---\n";
            cout << "Enter password: ";
            cin >> password2;

            ifstream fin("password.txt") ;
            if(!fin)
            {
                cout <<"File not opened" ; 
                return;
            }
            fin >> password1 ;
            fin .close() ;

            if (password2 == password1)
            {
                cout << "Login successful\n";
                end = true ;
                break ;    
            }
            else
            {
                cout << "Login  un successful\n";
                break ;  
            }
          } 

        default:
            cout << "wrong choice ";
        }

        if(end)
        {
            break ;
        }
    }

    information_Patient () ;
    return;

}




void information_Patient ()
{

    string Gender ;
    int Age ;
    float Weight ;
    string Height ;
    cout << "please Enter informaition ." << endl;
    cout <<"write\t"<< "man or woman" << endl ;
    cout << "Gender: ";
    cin >> Gender;
    
    cout << "Age: ";
    cin >> Age;
    
    cout << "Weight (kg): ";
    cin >> Weight;
    
    cout << "Height (cm): ";
    cin >> Height ;

    string National_ID_Code ;
    string Symptoms ;
    string Prescription_Drugs ;
    string  frist_name , last_name ; 

    cout <<"National_ID_Code: ";
    cin >> National_ID_Code ;

    cin.ignore() ;
    cout <<"frist_name :  " ;
    getline(cin,frist_name) ;

    cout <<"last_name :  ";
    getline(cin,last_name) ;

    cout << "please  write your symptoms" << endl ;
    string arr_emergency[8] = 
    {
    " 1. severe bleeding"
    ,"2. heart palpitations"
    ,"3. stroke"
    ,"4. limb amputation"
    ,"5. severe injury"
    ,"6. burn"
    ,"7. shortness of breath"
    ,"8. choking"
    } ;

    string arr_mental[2] = {"9. anxiety","10. stress"} ;

    for (int i = 0; i < 8; i++)
    {
        cout << arr_emergency[i]  <<"\t" ;  
    }

    cout<<"\nmental" << endl ;

    for (int j = 0; j < 2; j++)
    {
        cout << arr_mental[j] <<"\t" ;
    }
    
    cout << "\nSymptoms: ";
    getline(cin, Symptoms) ;

    cout << "Prescription_Drugs: " ;
    getline(cin, Prescription_Drugs) ;  



    ofstream file("Patient.txt");
    if(!file)
    {
        cout << "File not opened";
        return;
    }

    file << "\n*---Identity Information---*" << endl;
    file << "frist name :" << frist_name <<endl  ;
    file << "last name :" << last_name << endl ;
    file << "National ID Code: " << National_ID_Code << endl;


    file << "*---Personal Information---*" << endl;
    file << "Gender: " << Gender << endl;
    file << "Age: " << Age << endl;
    file << "Weight: " << Weight << endl;
    file << "Height: " << Height << endl;


    file << "\n*---Medical Information---*" << endl;
    file << "Symptoms: " << Symptoms << endl;
    file << "Prescription Drugs: " << Prescription_Drugs << endl;    
    file.close() ;
    cout << "\n Patient information saved successfully!\n\n";
    ifstream uin("Patient.txt",ios::in);
    if(!uin)
    {
        cout << "File not opened";
        return;
    }
    string line12 ;
    while(getline(uin,line12))
    {
        if(line12.find("Symptoms: ") == 0)
        {
            line12 = line12.substr(10) ;
            if(   line12.find("severe bleeding") != string::npos 
                ||line12.find("heart palpitations") != string::npos
                ||line12.find("stroke") != string::npos
                ||line12.find("limb amputation") != string::npos
                ||line12.find("severe injury") != string::npos
                ||line12.find("burn") != string::npos
                ||line12.find("shortness of breath") != string::npos
                ||line12.find("choking") != string::npos
              )
            {
                cout  <<"Emergency symptom detected:\n" ;
                cout  << "This patient belongs to the emergency symptoms " ;
                Emergency();
                return;
            }
            else if (line12.find("anxiety") != string::npos ||line12.find("stress") != string::npos)
            {
                cout  <<"Mental symptom detected: "<< "This patient belongs to the mental symptoms: "<< endl ;
                mental();
                return;
            }
            else 
            {
                if (Age < 18)
                {
                    cout << "This patient belongs to the Pediatrics department." ;
                    children() ;
                    return ;
                }
        
            }
              
        }
    }

}



int Blood_Pressure(int x)
{
    cout << "\nanswer this part questions \n\n" ;
    cout << "Daily salt Consumption ?"<< endl ;
    cout << "{1. Low (0 mg)}  {2. Medium (2 mg)} {3. high (5 mg)} " << endl ;
    cout <<"write number  : 1 or 2 or 3" << endl;
    int k;
    cin >> k;
    int option ;
    if(k == 1)
    {
        option = 0 ;
    }
    else if(k == 2)
    {
        option = 2 ; 
    }
    else if(k == 3)
    {
        option = 5 ;
    }
    return x + 40 + option ;
    
}




void blood_typing()
{
    ofstream nout("blood_typ.txt") ;
    if (!nout)
    {
        cout << "file not opened" ;
        return;
    }
    
    cout <<"what is your mother blood typ ?  (O) or (A)  or (B)  or (AB)" << endl ;
    string typ1;

    getline(cin,typ1) ;
    cout << "Is your mother Rh ? (+) or (-)" << endl ;
    string rh1;
    getline(cin,rh1) ;

    cout <<"what is your father blood typ ?  (O)   or (A)  or (B)  or (AB)"<< endl ;
    string typ2;
    getline(cin,typ2) ;
    cout << "Is your father Rh ? (+) or (-) "  << endl ;
    string rh2;
    getline(cin,rh2) ;

    nout <<"mother\n" << "blood typ : " << typ1 << endl ;
    nout <<"Rh  : " << rh1 << endl ;
    nout << "father\n"<< "blood typ : " << typ2 << endl ;
    nout <<"Rh : " << rh2 << endl ;    
    string child_typ = "none of thise" ;

    int n = rand() % 3 ; // 0='A'     1= "AB"    2='b'
    int m = rand() % 2 ; // 0='A'     2='b'

    if(typ1 == "AB" && typ2 != "AB")
    {
        if(n == 0)
        {
            child_typ = "A" ;
        }
        else if(n == 1) 
        {
            child_typ = "AB" ;
        }
        else if(n == 2)
        {
            child_typ = "B" ;
        }
    }
    else if(typ1 != "AB" && typ2 == "AB")
    {
        if(n == 0)
        {
            child_typ = "A" ;
        }
        else if(n == 1) 
        {
            child_typ = "AB" ;
        }
        else if(n == 2)
        {
            child_typ = "B" ;
        }
    }
    else if(typ1 == "AB" && typ2 == "AB")
    {
            child_typ = "AB" ;
    }



    else if(typ1 == "O" && typ2 != "O")
    {
            child_typ = typ2 ;
    }
    else if(typ1 != "O" && typ2 == "O")
    {
            child_typ = typ1 ;
    }
    else if(typ1 == "O" && typ2 == "O")
    {
            child_typ = "O" ;
    }




    else if(typ1 == "A" && typ2 != "A")
    {
        if (m == 0)
        {
            child_typ = "B" ;
        }        
        if (m == 1)
        {
            child_typ = "A" ;
        }
        
    }  
    else if(typ1 != "A" && typ2 == "A")
    {
        if (m == 0)
        {
            child_typ = "B" ;
        }        
        if (m == 1)
        {
            child_typ = "A" ;
        }
        
    } 
    else if(typ1 == "A" && typ2 == "A") 
    {
            child_typ = "A" ;
    }



    else if(typ1 == "B" && typ2 != "B")
    {
        if (m == 0)
        {
            child_typ = "B" ;
        }        
        if (m == 1)
        {
            child_typ = "A" ;
        }
        
    }
    else if(typ1 != "B" && typ2 == "B")
    {
        if (m == 0)
        {
            child_typ = "B" ;
        }        
        if (m == 1)
        {
            child_typ = "A" ;
        }
        
    }
    else if(typ1 == "B" && typ2 == "B") 
    {
            child_typ = "B" ;
    } 



    string child_rh ;
    int k = rand() % 2 ;//    0="+"   1= "-"

    if(rh1 == "-" && rh2 == "-")
    {
        child_rh = "-";
    }

    else if(rh1 == "-" && rh2 == "+")
    {
        if (k == 0)
        {
            child_rh = "+";
        }        
        else if (k == 1)
        {
            child_rh = "-";
        }
    }

    else if(rh1 == "+" && rh2 == "-")
    {
        if (k == 0)
        {
            child_rh = "+";
        }        
        else if (k == 1)
        {
            child_rh = "-";
        }
    }

    else if(rh1 == "+" && rh2 == "+")
    {
        if (k == 0)
        {
            child_rh = "+";
        }        
        else if (k == 1)
        {
            child_rh = "-";
        }
    }

    ofstream lout("Patient.txt",ios::app) ;
    if (!lout)
    {
        cout << "file not opened" ; 
        return;     
    }

    nout << "child" << endl ;
    nout << "child_typ :" << child_typ << endl ;
    nout << "child_rh :"  << child_rh << endl ;
    lout <<"\n---blood_typing--- " << endl;
    lout << "blood typ :" << child_typ << child_rh << endl ;
    lout.close();
    nout.close();
 
}





void Emergency()
{
    ifstream fin("Patient.txt") ;
    if(!fin)
    {
        cout <<"File not opened" ; 
    }

    string line2;
    float x ;

    while (getline(fin,line2))
    {
        if(line2.find("Weight: ") == 0)
        {
            line2 = line2.substr(8) ;
            x = stof(line2) ;
        }
    }

    fin.close() ;
    int SBP = Blood_Pressure(x);

    ofstream sout("Patient.txt", ios::app);
    if(!sout)
    {
        cout << "file not opened" ;
        return ;
    }

    sout << "\n*--- Emergency Information ---*\n";
    sout << "SBP: " << SBP << endl;
    int n ;
    cout << " Does the patient use painkillers? (1. Yes    2.  No)   write number"  << endl;
    cin >> n ;

    if(n == 1)
    {
        sout << "\n-- Drug Interaction Check--" << "\nThere is a drug interaction"<< endl ;
    }

    sout.close();

    ifstream zin("Patient.txt") ;
    if(!zin)
    {
        cout << "file not opened" ;
        return ;
    }

    string line ;
    bool found_drug = false ;
    cin.ignore();

    while(getline(zin,line))
    {
        if(line.find("Prescription Drugs: ") == 0)
        {
            line = line.substr(20) ;
            found_drug = true ;
            break;
        }
    }
    zin.close();

    sout.open("Patient.txt",ios::app);
    if (!sout)
    {
        cout << "file not opened";
        return;
    }
    
    if(found_drug)
    {
        if(line.find("Warfarin") != string::npos)
        {
            sout << "\nDrug Interaction Check because of Warfarin" << endl;
        }
    }
    sout.close();

    blood_typing() ;

    int V = rand() % 6 ;
    int M = rand() % 6 ;
    int E = rand() % 6 ;

    sout.open("Patient.txt", ios::app);
    if(!sout)
    {
        cout << "file not opened" ;
        return ;
    }

    int gcs = V + M + E ;

    sout << "\n-- GCS --\n";
    sout << "Eye Response : " << E << endl;
    sout << "Verbal Response : " << V << endl;
    sout << "Motor Response : " << M << endl;
    sout << "GCS : " << gcs << endl;

    sout.close() ;
    while (1)
    {
        if (gcs >= 3 && gcs <= 8)
        {
            cout << "The patient is in a very critical condition with a high probability of coma." << endl ;
            break;
        }

        else if (gcs >= 9 && gcs <= 12)
        {
            cout << "The patient has a moderate injury and needs close medical monitoring." << endl;
            break;
        }  

        else if (gcs >= 13 && gcs <= 15)
        {
            cout << "The patient is conscious and stable." << endl;
            break;
        }
    }
    

    ofstream hout("Admission.txt",ios::app) ;
    if (!hout)
    {
        cout << "file not opened" ;
        return ;        
    }    

    ofstream kout("Discharge.txt",ios::app) ;
    if (!kout)
    {
        cout << "file not opened" ;
        return ;        
    }

    ifstream jin("Patient.txt") ;
    if (!jin)
    {
        cout << "file not opened" ;
        return ;        
    }

    string line5 ;

    while (getline(jin,line5))
    {
        if (line5.find("frist name :") == 0)
        {
            line5 = line5.substr(12) ;
            break;
        }
        
    }

    ifstream min("Patient.txt") ;
    if (!min)
    {
        cout << "file not opened" ;
        return ;      
    }

    string line4 ;
    int d ;

    while (getline(min,line4))
    {
        if (line4.find("GCS : ") == 0)
        {
            line4 = line4.substr(6) ;
            d = stoi(line4) ;
            if (d < 13)
            {
                hout << line5 << endl;
                hout.close();
                min.close();
                break;
            }
            else if(d >= 13)
            {
                kout << line5 << endl ;
                kout.close();
                min.close();
                break;
            }
            
        }

        else if(line4.find("Symptoms: ") == 0)
        {
            line4 = line4.substr(10) ; 
            if (   line4.find("severe bleeding") != string::npos 
                || line4.find("limb amputation") != string::npos 
                || line4.find("choking") != string::npos 
                || line4.find("stroke") != string::npos 
                || line4.find("severe injury") != string::npos 
               )
            {
                hout << line5 << endl;
                hout.close();
                min.close();
                break;
            }
            else
            {
                kout << line5 << endl;
                kout.close();
                min.close();
                break;
            }
            
        }
        
    } 

    donate_blood();

}



void donate_blood()
{

    cout << "do you want to donate blood ?  (1. yes   2. no ) " << endl ;

    ofstream fout("number_typ.txt") ;
    if (!fout)
    {
        cout << "file not opened" ;
        return;
    }

    fout << "A+"  <<"\t2" <<endl ;
    fout << "A-"  <<"\t2" <<endl ;
    fout << "B+"  <<"\t2" <<endl ;
    fout << "B-"  <<"\t2" <<endl ;
    fout << "AB+" <<"\t2" <<endl ;
    fout << "AB-" <<"\t2" <<endl ;
    fout << "O+"  <<"\t2" <<endl ;
    fout << "O-"  <<"\t2" <<endl ;
    fout.close();

    int a ;
    cin >> a ;
    switch (a)
    {

    case 1:
    {

        ofstream bout("blood_bank.txt");
        if (!bout)
        {
            cout << " file not opened" ;
            return;
        }

        bout << "\n*---information donate blood---*" << endl ;

        ifstream hin("Patient.txt", ios::in) ;
        if (!hin)
        {
            cout << "file not opened" ;
            return ;      
        }        

        ifstream oin("blood_typ.txt", ios::in) ;
        if (!oin)
        {
            cout << "file not opened" ;
            return ;      
        }

        time_t now = time(0) ;
        tm* zaman = localtime(&now) ;
        bout  << "date : "<< 1900 + zaman->tm_year << " / " << 1 + zaman->tm_mon << " / " << zaman->tm_mday;

        string line8 ;
        string line9 ;
        while (getline(hin,line8))
        {
            if (line8.find("frist name :") == 0)
            {
                line8 = line8.substr(12) ;
                bout << "\nname : " << line8  << endl;
                break;
            }
        }       
        
        while (getline(oin,line9))
        {
            if (line9.find("child_typ :") == 0) 
            {
                line9 = line9.substr(11) ;
                bout << "blood_typ : "<< line9 ;
            }            
            
            else if (line9.find("child_rh :") == 0) 
            {
                line9 = line9.substr(10) ;
                bout << line9  << endl;
            }

        }
        
        hin.close() ;
        oin.close() ;
        bout.close() ;

        use_blood();

        break;

    }

    case 2:
    {
        use_blood();
        break;
    }  
    
    default:
        cout << "wrong choice try agane" ;
        break;
    }
        
    return;

}




void use_blood()
{


    ifstream min("blood_bank.txt");
    if (!min)
    {
        cout <<"file not opened" ;
        return;
    }

    string blood_typ;
    while (getline(min,blood_typ))
    {
        if (blood_typ.find("blood_typ : ") == 0)
        {
            blood_typ = blood_typ.substr(12);
            break;
        }
        
    }

    ifstream qin("number_typ.txt");
    if (!qin)
    {
        cout <<"file not opened" ;
        return;
    }

     ofstream mout("temp.txt");
     if (!mout)
     {
         cout <<"file not opened" ;
         return;
     }

    string number;
    while (getline(qin,number))
    {
        if (number.rfind(blood_typ + "\t", 0) == 0)
        {
            size_t tab = number.find('\t'); 
            string type = number.substr(0, tab);
            int k = stoi(number.substr(tab + 1));
            k++;
            mout << type << "\t" << k << endl ;
        }
        else
        {
            mout << number << endl ;
        }
        
    }
    qin.close();
    mout.close();

    remove("number_typ.txt");
    rename("temp.txt", "number_typ.txt");

    ifstream din("Patient.txt") ;
    if (!din)
    {
        cout << "file not opened" ;
        return ;        
    }
    
    cout << "do you want to use  blood units (1. yes   2. no) " << endl;
    int e ;
    cin >> e ;
    string line10 ;

    if (e == 1)
    {
        while (getline(din,line10))
        {
            if (line10.find("Symptoms: ") == 0)
            {
                line10 = line10.substr(10) ;
                if (line10.find("severe injury") != string::npos || line10.find("limb amputation") != string::npos )
                {
                    din.close();
                    
                    ifstream pin("number_typ.txt");
                    if (!pin)
                    {
                        cout <<"file not opened" ;
                        return;
                    }

                    ofstream jout("temp2.txt");
                    if (!jout)
                    {
                        cout <<"file not opened" ;
                        return;  
                    }
                    
                     string line13 ;
                    cout << "write blood typ and RH" <<endl ;
                    cin.ignore();
                    string g;
                    getline(cin,g);	

                    if (g == "AB+") //   1. (A+)   2. (A-)	3. (B+)	  4. (B-) 	5. (AB+)  6. (AB-)	7. (O+)   8. (O-)
                    {
                        int n =  1 + rand() % 8 ; 
                        if (n == 1)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("A+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }   
                        }
                        else if (n == 2)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("A-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                    
                        else if (n == 3)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("B+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                    
                        else if (n == 6)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("B-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                    
                        else if (n == 5)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("AB+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                    
                        else if (n == 6)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("AB-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                    
                        else if (n == 7)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                    
                        else if (n == 8)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }   
                    }
                    else if ( g == "AB-") // 1. (AB-), 2. (O-) , 3. (A-), 4. (B-)
                    {
                        int k =  1 + rand() % 4 ;
                        if (k == 1)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("AB-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }                         
                        }
                        else if (k == 2)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                     
                        else if (k == 3)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("A-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                     
                        else if (k == 4)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("B-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }  
                    }
                    else if ( g == "B+") // 1. (O+), 2. (O-) , 3. (B+), 4. (B-)
                    {
                        int p =  1 + rand() % 4 ;
                        if (p == 1)
                        { 
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }                       
                        }
                        else if (p == 2)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }     
                        }                     
                        else if (p == 3)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("B+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                     
                        else if (p == 4)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("B-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        } 
                    }
                    else if ( g == "B-") // 1. (O-), 2. (B-)
                    {
                        int p =  1 + rand() % 4 ;
                        if (p == 1)
                        { 
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }                       
                        }
                        else if (p == 2)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("B-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }     
                        } 
                    }
                    else if ( g == "A+") // 1. (O+), 2. (O-) , 3. (A+), 4. (A-)
                    {
                        int p =  1 + rand() % 4 ;
                        if (p == 1)
                        { 
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }                       
                        }
                        else if (p == 2)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }     
                        }                     
                        else if (p == 3)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("A+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        }                     
                        else if (p == 4)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("A-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            } 
                        } 
                    }
                    else if ( g == "A-") // 1. (O-), 2. (A-)
                    {
                        int p =  1 + rand() % 4 ;
                        if (p == 1)
                        { 
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }                       
                        }
                        else if (p == 2)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("A-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }     
                        } 
                    }
                    else if ( g == "O+") // 1. (O-), 2. (O+)
                    {
                        int p =  1 + rand() % 4 ;
                        if (p == 1)
                        { 
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O-\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }                       
                        }
                        else if (p == 2)
                        {
                            while(getline(pin,line13))
                            {
                                if (line13.rfind("O+\t",0) == 0)
                                {
                                    size_t taab = line13.find('\t'); 
                                    string type_ = line13.substr(0, taab);
                                    int s = stoi(line13.substr(taab + 1));
                                    if (s > 0)
                                    {
                                        s--;
                                    }
                                    else
                                    {
                                        cout << "This blood type is not available." ;
                                        break;
                                    }
                                    jout << type_ << "\t" << s << endl ;  
                                }
                                else
                                {
                                    jout << line13 << endl ;
                                }
                            }     
                        } 
                    }
                    else if ( g == "O-") 
                    { 
                        while(getline(pin,line13))
                        {
                            if (line13.rfind("O-\t",0) == 0)
                            {
                                size_t taab = line13.find('\t'); 
                                string type_ = line13.substr(0, taab);
                                int s = stoi(line13.substr(taab + 1));
                                if (s > 0)
                                {
                                    s--;
                                }
                                else
                                {
                                    cout << "This blood type is not available." ;
                                    break;
                                }
                                jout << type_ << "\t" << s << endl ;  
                            }
                            else
                            {
                                jout << line13 << endl ;
                            }
                        }                           
                    }

                    pin.close();
                    jout.close();

                    remove("number_typ.txt");
                    rename("temp2.txt", "number_typ.txt");
                }
                else
                {
                    cout <<  "the use of blood units is not posible" ;
                    break;
                } 
            }
        }

    }
}





void mental()
{
    ofstream fout("Patient.txt", ios::app) ;
    if (!fout)
    {        
        cout << "file not opened" ;
        return ;
    }
   
        cout << "(This section is related to Anxiety.)"<<endl;
        cout<< "Please indicate how true each statement is for you using a number between 1 and 4." << endl ;
        cout << "\n(1) <-- Does not apply to me at all"<< endl ;
        cout << "(2) <-- Applies to me to a small extent"<< endl;
        cout << "(3) <-- Applies to me to a large extent"<< endl ;
        cout << "(4) <-- Applies to me completely and intensely"<< endl ;

        int n ;
        while (true) 
        {
            cout << "\nI worry excessively about everyday matters" << endl;
            cin >> n;
            if (n >= 1 && n <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }


        int j ;
        while (true) 
        {
            cout << "I feel anxious when talking to strangers." << endl;
            cin >> j;
            if (j >= 1 && j <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }
        

        int k ;
        while (true) 
        {
            cout << "It is very important to me if someone is upset with me." << endl;
            cin >> k;
            if (k >= 1 && k <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }


        int  Anxiety = k + j + n ;
        fout << "\n*---This section is related to mental---*\n";
        fout << "--Anxiety--" <<endl ;
        fout << "I worry excessively about everyday matters" <<"\tScore : "<< n << endl;
        fout << "I feel anxious when talking to strangers." <<"\tScore : "<< k << endl;
        fout << "It is very important to me if someone is upset with me." <<"\tScore : "<< j << endl;


        if ( Anxiety < 7 && Anxiety > 2)
        {
            fout << "Anxiety Level : " << "\tLow " << endl ;
        }        
        else if ( Anxiety < 10 && Anxiety > 6)
        {
            fout << "Anxiety Level : " << "\tMedium " << endl ;
        }        
        else if ( Anxiety < 13 && Anxiety > 9)
        {
            fout << "Anxiety Level : " << "\tHigh \n" << endl ;
        }
        

        cout << "\nThis section is related to Depression.\n"<<endl;
        cout<< "Please indicate how true each statement is for you using a number between 1 and 4." << endl ;
        cout << "(1) <-- Does not apply to me at all"<< endl ;
        cout << "(2) <-- Applies to me to a small extent"<< endl;
        cout << "(3) <-- Applies to me to a large extent"<< endl ;
        cout << "(4) <-- Applies to me completely and intensely"<< endl ;
        

        int p ;
        while (true) 
        {
            cout << "\nFeelings of guilt or worthlessness" << endl;
            cin >> p;
            if (p >= 1 && p <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }


        int m ;
        while (true) 
        {
            cout << "I often feel sad or depressed " << endl;
            cin >> m;
            if (m >= 1 && m <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }
        

        int d ;
        while (true) 
        {
            cout << "I feel hopeless or uncertain about the future" << endl;
            cin >> d;
            if (d >= 1 && d <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }


        int c ;
        while (true) 
        {
            cout << "I blame myself excessively " << endl;
            cin >> c;
            if (c >= 1 && c <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }


        int Depression = p + m + c + d ;
        fout << "--Depression--" <<endl ;
        fout << "Feelings of guilt or worthlessness" <<"\tScore : "<< p << endl;
        fout << "I often feel sad or depressed "<<"\tScore : "<< m << endl;
        fout << "I feel hopeless or uncertain about the future." <<"\tScore : "<< d << endl;
        fout << "I blame myself excessively " <<"\tScore : "<< c << endl;


        if ( Depression < 9 && Depression > 3)
        {
            fout << "Depression Level : " << "\tLow " << endl ;
        }        
        else if ( Depression < 13 && Depression > 8)
        {
            fout << "Depression Level : " << "\tMedium " << endl ;
        }        
        else if ( Depression < 17 && Depression > 12)
        {
            fout << "Depression Level : " << "\tHigh " << endl ;
        }


        cout << "\nThis section is related to Stress.\n"<<endl;
        cout<< "Please indicate how true each statement is for you using a number between 1 and 4." << endl ;
        cout << "(1) <-- Does not apply to me at all"<< endl ;
        cout << "(2) <-- Applies to me to a small extent"<< endl;
        cout << "(3) <-- Applies to me to a large extent"<< endl ;
        cout << "(4) <-- Applies to me completely and intensely"<< endl ;


        int s ;
        while (true) 
        {
            cout << "\nIn difficult situations, I feel like I am losing control." << endl;
            cin >> s;
            if (s >= 1 && s <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }


        int a ;
        while (true) 
        {
            cout << "I can not  easily distance myself from stressful thoughts" << endl;
            cin >> a;
            if (a >= 1 && a <= 4) 
            {
                break; 
            }
            cout << "the score is wrong, try again" << endl;
        }
        

        int Stress = a + s ;
        fout << "--Stress--" <<endl ;
        fout << "In difficult situations, I feel like I am losing control." <<"\tScore : "<< s << endl;
        fout << "I can not  easily distance myself from stressful thoughts" <<"\tScore : "<< a << endl;


        if ( Stress < 7 && Stress > 2)
        {
            fout << "Stress Level : " << "\tLow " << endl ;
        }        
        else if ( Stress < 10 && Stress > 6)
        {
            fout << "Stress Level : " << "\tMedium " << endl ;
        } 
   
        fout.close();

}



void children()
{
    ifstream fin("Patient.txt") ;
    if (!fin)
    {
        cout << "file not opened " ;
        return;
    }

    string line6 ;
    float height ; 

    while (getline(fin,line6))
    {
        if (line6.find("Height: ") == 0)
        {
            line6 = line6.substr(8) ;
            height = stoi(line6);
            break;
        }
    }

    string line7;
    float weight ;

    while (getline(fin,line7))
    {
        if (line7.find("Weight: ") == 0)
        {
            line7 = line7.substr(8) ;
            weight = stof(line7) ;
            break;            
        }
    }   

    fin.close();
    height = height / 100 ;
    float BMI = 0;
    BMI = (weight) /((height) * (height) ) ;

    cout << "BMI = " << BMI << endl;

    ofstream fout("Patient.txt", ios::app) ;
    if (!fout)
    {
        cout << "file not opened " ;
        return;
    }

    fout << "BMI = "  << BMI << endl ;
    fout.close();
  
}