//152120251033 Hasancan Kasli   28.12.2026

#ifndef INPUTUTILS_H
#define INPUTUTILS_H
#include <iostream>
#include <stdexcept>//runtime error icin
#include <string>
using namespace std;

template <typename T>//sablon gibi burda bi bosluk var sonra dolucak demek
T readValue(const string& question){
    T value;
    cout<<question;
    while (!(cin>>value)){
      if(cin.eof()) throw runtime_error("Girdi sonlandi");//eof=end of file  
        cin.clear();//cin duzeltmek icin
        cin.ignore(1000, '\n');//yanlis kismi silmek icin
        cout << "Gecersiz giris.\n" << question;
}
return value;
}


#endif