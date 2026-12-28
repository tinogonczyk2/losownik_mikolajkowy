#include "httplib.h"
#include <string>
#include <pqxx/pqxx>
#include <random>
#include <cstdlib>
using namespace std;

string losuj(const string& imie, const string& kod) {
    pqxx::connection polaczenie(getenv("DATABASE_URL"));
    pqxx::work transakcja(polaczenie);
    transakcja.exec("LOCK TABLE osoby");

    auto zgodny = transakcja.exec_params(
        "SELECT losowal, kogo_wylosowal FROM osoby WHERE imie = $1 AND kod = $2",
        imie, kod);
    if (zgodny.empty()) return "Nieprawidłowe imię lub kod";
    if (zgodny[0][0].as<bool>())
        return string("Już losowałeś/aś, Twoja osoba to ") + zgodny[0][1].c_str() + + "   MOŻESZ JUŻ ZAMKNĄĆ STRONĘ. DZIĘKI!";

    auto wynik = transakcja.exec("SELECT imie, wylosowany, losowal FROM osoby");
    int lo = wynik.size();

    int licz = 0;
    for (int i = 0; i < lo; i++)
        if (wynik[i][2].as<bool>()) licz++;

    int los = -1;
    if (licz == lo - 2) {
        for (int i = 0; i < lo; i++) {
            if (!wynik[i][1].as<bool>() && !wynik[i][2].as<bool>()
                && imie != wynik[i][0].c_str()) los = i;
        }
    }

    if (los == -1) {
        random_device rd;
        mt19937_64 gen(rd());
        uniform_int_distribution<int> d(0, lo - 1);
        do {
            los = d(gen);
        } while (wynik[los][1].as<bool>() || imie == wynik[los][0].c_str());
    }

    string wylosowany = wynik[los][0].c_str();
    transakcja.exec_params(
        "UPDATE osoby SET wylosowany = TRUE WHERE imie = $1", wylosowany);
    transakcja.exec_params(
        "UPDATE osoby SET losowal = TRUE, kogo_wylosowal = $2 WHERE imie = $1",
        imie, wylosowany);
    transakcja.commit();

    return "Osoba którą wylosowałeś/aś: " + wylosowany + ". ZAPAMIĘTAJ!" + "   MOŻESZ JUŻ ZAMKNĄĆ STRONĘ. DZIĘKI!";
}

int main() {
    httplib::Server serwer;

    serwer.Get("/", [](const httplib::Request&, httplib::Response& odp) {
        string html =
            "<h1>Losownik mikołajkowy 2026/2027</h1>"
            "<form method='post' action='/losuj'>"
            "Imię: <input name='imie'><br><br>"
            "Kod: <input name='kod' type='password'><br><br>"
            "<button>Losuj</button>"
            "</form>";
        odp.set_content(html, "text/html; charset=utf-8");
    });

    serwer.Post("/losuj", [](const httplib::Request& zap, httplib::Response& odp) {
        string imie = zap.get_param_value("imie");
        string kod = zap.get_param_value("kod");

        string komunikat = losuj(imie, kod);
        odp.set_content(komunikat, "text/plain; charset=utf-8");
    });

    serwer.listen("0.0.0.0", 8080);
}