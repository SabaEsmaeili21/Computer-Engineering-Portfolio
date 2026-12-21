#include <iostream>
#include "Command.hpp"
using namespace std;

Command parseCommand(string cmd) {
    if (cmd == "register") return Command::REGISTER;
    if (cmd == "report_portfolio") return Command::REPORT_PORTFOLIO;
    if (cmd == "sell_order") return Command::SELL_ORDER;
    if (cmd == "buy_order") return Command::BUY_ORDER;
    if (cmd == "report_company") return Command::REPORT_COMPANY;
    if (cmd == "cancel_order") return Command::CANCEL_ORDER;
    return Command::UNKNOWN;
}
