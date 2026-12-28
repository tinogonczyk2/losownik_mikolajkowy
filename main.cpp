#include <iostream>
#include <random>
#include <pqxx/pqxx>
#include <cstdlib>
using namespace std;

int main() {
    const int lo = 7;
    string tabdan[lo][4];

    pqxx::connection polaczenie(getenv("DATABASE_URL"));
pqxx::work transakcja(polaczenie);
transakcja.exec("LOCK TABLE osoby");

auto wynik = transakcja.exec(
    "SELECT imie, wylosowany, losowal, kogo_wylosowal FROM osoby");

for (int i = 0; i < lo; i++) {
    tabdan[i][0] = wynik[i][0].c_str();
    tabdan[i][1] = wynik[i][1].as<bool>() ? "T" : "N";
    tabdan[i][2] = wynik[i][2].as<bool>() ? "T" : "N";
    tabdan[i][3] = wynik[i][3].c_str();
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
    cout << "Podaj otrzymany kod dostępu: ";
string kod;
cin >> kod;

auto zgodny = transakcja.exec_params(
    "SELECT 1 FROM osoby WHERE imie = $1 AND kod = $2", imie, kod);

if (zgodny.empty()) {
    cout << "Kod nie jest prawidłowy, upewnij się że został wpisany dokładnie" << endl;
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
        int los = znacz;
if (los == -1) {
    do {
        los = d(gen);
    } while (tabdan[los][1] != "N" || los == userindex);
}

transakcja.exec_params(
    "UPDATE osoby SET wylosowany = TRUE WHERE imie = $1", tabdan[los][0]);
transakcja.exec_params(
    "UPDATE osoby SET losowal = TRUE, kogo_wylosowal = $2 WHERE imie = $1",
    imie, tabdan[los][0]);
transakcja.commit();

cout << "Osoba którą wylosowałeś/aś: " << tabdan[los][0];
    }
    cout << " ZAPAMIĘTAJ!!!" << endl;
    cout << "Dzięki za skorzystanie z losownika, możesz już zamknąć stronę" << endl;
    cout << endl << endl << endl;
}