#include<bits/stdc++.h>
using namespace std;

// Liskov substituiton Principle (LSP)
class DepositOnlyAccount{
    public:
    virtual void deposit(double amount) = 0;
    virtual ~DepositOnlyAccount() {};
};

class WithdrawableAccount: public DepositOnlyAccount{
    public:
    virtual void withdraw(double amount) = 0;
    virtual ~WithdrawableAccount() {};
};

class SavingsAccount: public WithdrawableAccount{
    private:
        double amount;
    public:
    SavingsAccount(){
        this->amount=0;
    }

    void deposit(double amount) override {
        this->amount+=amount;
        cout<<"Deposited "<< amount <<" rupees."<<" New Balance: "<<this->amount<<endl;
    }

    void withdraw(double amount) override {
        if(amount > this->amount){
            cout<<"Insufficient balance."<<endl;
            return;
        }
        this->amount-=amount;
        cout<<"Withdrawn "<< amount <<" rupees."<<" New Balance: "<<this->amount<<endl;
    }
};

class CurrentAccount: public WithdrawableAccount{
    private:
        double amount;
    public:
    CurrentAccount(){
        this->amount=0;
    }

    void deposit(double amount) override {
        this->amount+=amount;
        cout<<"Deposited "<< amount <<" rupees."<<" New Balance: "<<this->amount<<endl;
    }

    void withdraw(double amount) override {
        if(amount > this->amount){
            cout<<"Insufficient balance."<<endl;
            return;
        }
        this->amount-=amount;
        cout<<"Withdrawn "<< amount <<" rupees."<<" New Balance: "<<this->amount<<endl;
    }
};

class FixedTerm: public DepositOnlyAccount{
    private:
        double amount;
    
    public:
        FixedTerm(){
            this->amount=0;
        }

    void deposit(double amount) override {
        this->amount+=amount;
        cout<<"Deposited "<< amount <<" rupees."<<" New Balance: "<<this->amount<<endl;
    }
};


class BankClient{
    private :
    vector<WithdrawableAccount*> withdrawableAccounts;
    vector<DepositOnlyAccount*> depositOnlyAccounts;

    public:
    BankClient(vector<WithdrawableAccount*> withdrawableAccounts,
    vector<DepositOnlyAccount*> depositOnlyAccounts) {
        this->withdrawableAccounts=withdrawableAccounts;
        this->depositOnlyAccounts=depositOnlyAccounts;
    }
    void processTransaction(){
        for(auto& wa:withdrawableAccounts){
            wa->deposit(1000);
            wa->withdraw(500);
        }

        for(auto& da:depositOnlyAccounts){
            da->deposit(5000);
        }
    }
};

int main(){
    vector<WithdrawableAccount*> withdrawableAccounts;
    withdrawableAccounts.push_back(new SavingsAccount());
    withdrawableAccounts.push_back(new CurrentAccount());

    vector<DepositOnlyAccount*> depositOnlyAccounts;
    depositOnlyAccounts.push_back(new FixedTerm());
    BankClient* bank= new BankClient(withdrawableAccounts, depositOnlyAccounts);
    bank->processTransaction();
    return 0;
}