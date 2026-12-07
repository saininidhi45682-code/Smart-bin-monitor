
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
using namespace std;

class BinOverflowException : public runtime_error {
public:
    BinOverflowException(const string& msg) : runtime_error(msg) {}
};


class Bin {
private:
    int id;                   
    const double capacity;   
	    double level;            

public:
    
    Bin(int i, double cap, double lvl = 0) : id(i), capacity(cap), level(lvl) {
        if (cap <= 0 || lvl < 0 || lvl > cap) {
            throw invalid_argument("Bin ki capacity ya level galat hai!");
        }
    }

    
    Bin& operator+=(double waste) {
        if (waste <= 0) {
            throw invalid_argument("Kachra positive hona chahiye!");
        }
        if (level + waste > capacity) {
            ostringstream msg;
            msg << "Bin " << id << " OVERFLOW ho jayega! (khali jagah: "
                << (capacity - level) << " L)";
            throw BinOverflowException(msg.str());
        }
        level += waste;
        return *this;
    }

    
    bool operator>(const Bin& other) const {
        return fillPercent() > other.fillPercent();
    }

    int    getId()       const { return id; }
    double fillPercent() const { return level / capacity * 100; }

    void report() const {
        cout << "Bin " << id << " : " << level << "/" << capacity
             << " L  (" << fillPercent() << "% full)" << endl;
    }

    void empty() { level = 0; }   
};
class Monitor {
private:
    Bin* bins;   
    int  count;  

    int findIndex(int id) const {
        for (int i = 0; i < count; i++) {
            if (bins[i].getId() == id) return i;
        }
        throw invalid_argument("Aisa koi bin nahi hai!");
    }

public:
    Monitor(Bin* b, int n) : bins(b), count(n) {}

    void showAll() const {
        cout << "\n--- Saare Bins ---" << endl;
        for (int i = 0; i < count; i++) bins[i].report();
    }

    void addWaste(int id, double amount) {
        bins[findIndex(id)] += amount;   
    }

    void emptyBin(int id) {
        bins[findIndex(id)].empty();
    }

    void showPriority() const {
        int order[20];
        for (int i = 0; i < count; i++) order[i] = i;

        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - 1 - i; j++) {
                if (bins[order[j + 1]] > bins[order[j]]) {   
                    int temp = order[j];
                    order[j] = order[j + 1];
                    order[j + 1] = temp;
                }
            }
        }

        cout << "\n--- Priority List (pehle kaun sa khali karna hai) ---" << endl;
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". Bin " << bins[order[i]].getId()
                 << " (" << bins[order[i]].fillPercent() << "% full)" << endl;
        }
    }
};

bool readNumber(double& value) {
    if (cin >> value) return true;
    if (cin.eof()) return false;       
    cin.clear();                       
    string junk;
    getline(cin, junk);                
    throw invalid_argument("Number likhna hai, letters nahi!");
}
int main() {
    int total = 5;
    Bin bins[] = { Bin(1, 100, 85), Bin(2, 150, 60), Bin(3, 80, 72),
                   Bin(4, 200, 50), Bin(5, 120, 30) };
    Monitor monitor(bins, total);

    int choice = -1;
    while (choice != 0) {
        cout << "\n===== MENU =====" << endl
             << "1. Saare bins dekho" << endl
             << "2. Kachra add karo" << endl
             << "3. Bin khali karo" << endl
             << "4. Priority list dekho" << endl
             << "0. Exit" << endl
             << "Choice: ";

        try {   
            double c;
            if (!readNumber(c)) break;
            choice = (int)c;

            if (choice == 1) {
                monitor.showAll();
            } else if (choice == 2) {
                double id, amt;
                cout << "Bin ID: ";
                if (!readNumber(id)) break;
                cout << "Kitna kachra (L): ";
                if (!readNumber(amt)) break;
                monitor.addWaste((int)id, amt);
                cout << "Kachra add ho gaya." << endl;
            } else if (choice == 3) {
                double id;
                cout << "Bin ID: ";
                if (!readNumber(id)) break;
                monitor.emptyBin((int)id);
                cout << "Bin khali ho gaya." << endl;
            } else if (choice == 4) {
                monitor.showPriority();
            } else if (choice != 0) {
                cout << "Galat option, dobara try karo." << endl;
            }
        } catch (const BinOverflowException& e) {
            cout << "[OVERFLOW] " << e.what() << endl;
        } catch (const exception& e) {
            cout << "[ERROR] " << e.what() << endl;
        }
    }
    cout << "Bye!" << endl;
    return 0;
}
