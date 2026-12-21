#ifndef __COMMAND_HPP__
#define __COMMAND_HPP__

enum class Command {
    REGISTER,
    REPORT_PORTFOLIO,
    SELL_ORDER,
    BUY_ORDER,
    REPORT_COMPANY,
    CANCEL_ORDER,
    UNKNOWN
};

#endif