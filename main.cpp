#include <iostream>
#include <random>
#include <fstream>
using namespace std;

int main() {
    const int lo = 9;
    ifstream wejscie;
    string naglowek[4];
    string tabdan[lo][4];
    wejscie.open("baza_danych.txt");
    for(int i=0; i<4;i++){
        wejscie >> naglowek[i];
    }
    for(int i=0; i<lo; i++){
        for(int j=0; j<=3; j++){
            wejscie >> tabdan[i][j];
        }
    }
    cout << "Podaj imię: ";
    string imie;
    cin >> imie;
    int userindex=-1;
    for(int i=0; i<lo;i++){
        if(tabdan[i][0]==imie){
            userindex=i;
            break;
        }
    }
    if(userindex==-1){
        cout << "niestety imię podano nieprawidłowo, lub nie ma go na liście" << endl;
        return 0;
    }
    cout << endl;
    if(tabdan[userindex][2]=="T"){
        cout << "Już losowałeś/aś, a Twoja osoba to " << tabdan[userindex][3];
    }else{
        random_device rd;
        mt19937_64 gen(rd());
        uniform_int_distribution<size_t> d(0, lo-1);
        
        int licz=0;
        int znacz = -1;
        for(int i=0; i<lo;i++){
            if(tabdan[i][2]=="T"){
                licz++;
            }  
        }
        if(licz==lo-2){
            for(int j=0; j<lo; j++){
                if(tabdan[j][1]=="N" && tabdan[j][2]=="N" && j!=userindex){
                    znacz = j;
                    break;
                }
            }
        }
        if(znacz>-1){
            cout << "Osoba którą wylosowałeś/aś: " << tabdan[znacz][0];
            tabdan[znacz][1]="T";
            tabdan[userindex][3]=tabdan[znacz][0];
            tabdan[userindex][2]="T";
        }else{
            for(int i=1;i<1000;i++){
                int los = d(gen);
                if(tabdan[los][1]=="N" && imie != tabdan[los][0]){
                    tabdan[los][1]="T";
                    tabdan[userindex][3]=tabdan[los][0];
                    tabdan[userindex][2]="T";
                    cout << "Osoba którą wylosowałeś/aś: " << tabdan[los][0];
                    break;
                }
            }
        }
    }
    cout << " ZAPAMIĘTAJ!!!" << endl;
    cout << "Dzięki za skorzystanie z losownika, możesz już zamknąć stronę" << endl;
    cout << endl << endl << endl;
    ofstream wyjscie("baza_danych.txt");
    for(int i=0; i<4;i++){
        wyjscie << naglowek[i] << " ";
    }
    wyjscie << endl;
    for(int i=0; i<lo;i++){
        for(int j=0;j<=3;j++){
            wyjscie << tabdan[i][j] << " ";
        }
        wyjscie << endl;
    }
}