#include <iostream>
#include <fstream>
#include <map>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;
struct Account { string name; long long balance; };
class Bank {
    map<int, Account> accounts;
    void save() {
        ofstream f("accounts.txt");
        for (auto &p : accounts)
            f << p.first << ' ' << quoted(p.second.name) << ' ' << p.second.balance << '\n';
    }
    void log(int id, string action, long long amount) {
        ofstream f("history.txt", ios::app);
        f << id << ' ' << action << ' ' << amount << '\n';
    }
public:
    Bank() {
        ifstream f("accounts.txt");
        int id; Account a;
        while (f >> id >> quoted(a.name) >> a.balance) accounts[id]=a;
    }
    void create(int id, string name) {
        if(id<=0 || name.empty() || accounts.count(id)) { cout<<"Invalid or duplicate account\n"; return; }
        accounts[id]={name,0}; save(); cout<<"Account created\n";
    }
    void transact(int id, long long amount, bool deposit) {
        if(!accounts.count(id)||amount<=0||amount>1000000000LL) { cout<<"Invalid input\n"; return; }
        if(!deposit && accounts[id].balance<amount) { cout<<"Insufficient balance\n"; return; }
        accounts[id].balance += deposit ? amount : -amount;
        save(); log(id,deposit?"Deposit":"Withdrawal",amount); cout<<"Success\n";
    }
    void transfer(int from,int to,long long amount) {
        if(!accounts.count(from)||!accounts.count(to)||from==to||amount<=0||amount>1000000000LL) {cout<<"Invalid transfer\n";return;}
        if(accounts[from].balance<amount){cout<<"Insufficient balance\n";return;}
        accounts[from].balance-=amount; accounts[to].balance+=amount;
        save(); log(from,"Transfer-out",amount); log(to,"Transfer-in",amount); cout<<"Transfer successful\n";
    }
    void balance(int id) {
        if(accounts.count(id)) cout<<accounts[id].name<<" | Balance: INR "<<accounts[id].balance<<'\n';
        else cout<<"Account not found\n";
    }
    void history(int id) {
        if(!accounts.count(id)){cout<<"Account not found\n";return;}
        ifstream f("history.txt"); int n; string action; long long amount;
        while(f>>n>>action>>amount) if(n==id) cout<<action<<" INR "<<amount<<'\n';
    }
};
int main(){
    Bank bank;
    while(true){
        cout<<"\n1 Create  2 Deposit  3 Withdraw  4 Transfer\n5 Balance  6 History  0 Exit\nChoice: ";
        int c,id,to; long long amount; string name;
        if(!(cin>>c)||c==0) break;
        if(c<1||c>6){cout<<"Invalid choice\n";continue;}
        cout<<"Account ID: "; if(!(cin>>id)) break;
        if(c==1){cout<<"Name: ";getline(cin>>ws,name);bank.create(id,name);}
        else if(c==2||c==3){cout<<"Amount (whole INR): ";if(!(cin>>amount))break;bank.transact(id,amount,c==2);}
        else if(c==4){cout<<"Recipient ID and amount: ";if(!(cin>>to>>amount))break;bank.transfer(id,to,amount);}
        else if(c==5)bank.balance(id);
        else bank.history(id);
    }
}
