#include <iostream>
#include <map>
#include <string>
#include <vector>

class SCI {
public:
    SCI() : m_field{ 0 }
    {
    }

    int getField() const { return this->m_field; }
    void setField(int x) { this->m_field = x; }

    static int getGlobal() { return m_global; }
    static void setGlobal(int x) { m_global = x; }

private:
    int m_field;
    static int m_global;
};

class BankAccount {
private:
    static std::map<std::string, BankAccount*> account_list;
    std::string owner;
    std::string account_nr;
    std::vector <std::string> history;
    float balance;
public:
    void Wyplac(float sum) { 
        if (sum > 0 && sum <= this->balance) {
            this->balance -= sum;
            this->history.push_back("Wyplata: " + std::to_string(sum));
        }
        else {
            std::cout << "Enter valid sum of money or charge account" << std::endl;
        }
    }
    void Wplac(float sum) {
        if (sum > 0) {
            this->balance += sum;
            this->history.push_back("Wplata: " + std::to_string(sum));
        }
        else {
            std::cout << "Enter valid sum of money" << std::endl;
        }
    }
    float checkBalance() const { return this->balance; }
    void Przelej(float sum, std::string recepient_nr) {
        if (sum > 0 && sum <= this->balance) {
            std::cout << "Sender before: " << this->balance << std::endl;
            std::cout << "Recepient before: " << account_list.at(recepient_nr)->balance << std::endl;
            this->balance -= sum;
            account_list.at(recepient_nr)->balance += sum;
            std::cout << "Sender after: " << this->balance << std::endl;
            std::cout << "Recepient after: " << account_list.at(recepient_nr)->balance << std::endl;
            this->history.push_back("Przelew: " + std::to_string(sum));
            account_list.at(recepient_nr)->history.push_back("Otrzymany przelew: " + std::to_string(sum));
        }
        else {
            std::cout << "Enter valid sum of money or charge account" << std::endl;
        }
    }
    void wyswietl_info() {
        std::cout << "Balance: " << this->balance << std::endl;
        std::cout << "History: " << std::endl;
        for (std::string line : this->history) {
            std::cout << line << std::endl;
        }
    }
    BankAccount() {
        this->owner = "John Doe";
        this->account_nr = "00000000000";
        this->balance = 0;
    }
    BankAccount(std::string owner, std::string account_nr, float balance) : owner{ owner }, account_nr{ account_nr }, balance{ balance } {
        account_list.emplace(this->account_nr, this);
        
    };
};

std::map<std::string, BankAccount*> BankAccount::account_list;

int SCI::m_global = 64;

int main()
{
    SCI::setGlobal(67);

    const int size = 10;
    SCI sci[size];

    BankAccount user3("Cheryl Manson", "01955555145706668248041932", 5340.5);
    user3.Wyplac(300.56f);
    std::cout << user3.checkBalance() << std::endl;

    BankAccount user5("Leon S. Kennedy", "84531854985406018154756980", 3498.7f);
    BankAccount user6("Ashley Graham", "34753952398805916080887183", 7469.9f);

    user5.Przelej(3000.7f, "34753952398805916080887183");

    user5.Wyplac(-500);

    user5.wyswietl_info();
    user6.wyswietl_info();
}