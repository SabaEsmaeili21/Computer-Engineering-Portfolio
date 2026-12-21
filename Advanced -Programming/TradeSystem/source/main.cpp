#include <iostream>
#include <fstream>
#include <sstream>

#include "TradeSystem.hpp"
#include "CommandParser.hpp"
#include "Command.hpp"

using namespace std;

void Print(const string& text) {
    cout << text;
}

int main(int argc, char* argv[]){
    
    if (argc != 3)
    {
        cerr << "Usage: ./a.exe <companies.csv> <shareHolders.csv>\n";
        return 1;
    }
    TradeSystem tradeSystem(argv[1], argv[2]);

    string line;
    while(getline(cin, line)){
        istringstream cmdin(line);
        string command;
        cmdin >> command;

        switch (parseCommand(command)) {

            case Command::REGISTER: {
                string username;
                int credit;
                cmdin >> username >> credit;
                Print(tradeSystem.UserRegistration(username, credit));
                break;
            }

            case Command::REPORT_PORTFOLIO: {
                string username;
                cmdin >> username;
                Print(tradeSystem.ReportShareHolder(username));
                break;
            }

            case Command::SELL_ORDER: {
            string username, companyName;
            int shareCount;
            int sharePrice;

            cmdin >> username >> shareCount >> companyName >> sharePrice;

            Order newOrder{0, username, shareCount, companyName, sharePrice, Order::Type::SELL};
            Print(tradeSystem.SellShare(newOrder));
            break;
            }

            case Command::BUY_ORDER: {
                string username, companyName;
                int shareCount;
                int sharePrice;

                cmdin >> username >> shareCount >> companyName >> sharePrice;

                Order newOrder{0, username, shareCount, companyName, sharePrice, Order::Type::BUY};
                Print(tradeSystem.BuyShare(newOrder));
                break;
            }

            case Command::REPORT_COMPANY: {
                string companyName;
                cmdin >> companyName;
                Print(tradeSystem.ReportCompany(companyName));
                break;
            }

            case Command::CANCEL_ORDER: {
                int id;
                cmdin >> id;
                Print(tradeSystem.CancelOrder(id));
                break;
            }

            default:
                break;
        }
    }
}