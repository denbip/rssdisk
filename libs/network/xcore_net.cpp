#include "xcore_net.h"

std::uint32_t xcore::net::inet_aton(const std::string& ip, uint32_t added_mask)
{
    std::vector<std::string> exp = xxx::split(ip, '.');
    if (exp.size() != 4) return 0;

    std::uint32_t b3 { 0 };
    std::uint32_t b2 { 0 };
    std::uint32_t b1 { 0 };
    std::uint32_t b0 { 0 };

    xxx::stoi(exp[0], b3);
    xxx::stoi(exp[1], b2);
    xxx::stoi(exp[2], b1);
    xxx::stoi(exp[3], b0);

    return b3 * std::pow(256, 3) + b2 * std::pow(256, 2) + b1 * std::pow(256, 1) + b0 + added_mask;
}

std::string xcore::net::inet_ntoa(const std::uint32_t number)
{
    std::string ret;
    ret.reserve(15);
    for (int i = 24; i >= 0; i -= 8)
    {
        std::uint32_t n = (number >> i) & 0xFF;
        ret += std::to_string(n);
        if (i != 0) ret += '.';
    }
    return ret;
}

std::vector<std::string> xcore::net::ips_by_mask(const std::string& ip)
{
    std::vector<std::string> ret;

    auto f = ip.find("/");
    if (f != std::string::npos)
    {
        auto addr = xcore::net::inet_aton(ip.substr(0, f));

        std::int32_t mask { 0 };
        xxx::stoi(ip.substr(f + 1), mask);
        if (mask < 0) mask = 0;
        if (mask > 32) mask = 32;

        std::int32_t bits { 1 << (32 - mask) };
        for (auto i = 0u; i < bits; ++i)
        {
            ret.push_back(xcore::net::inet_ntoa(addr + i));
        }
    }
    else
    {
        ret.push_back(ip);
    }

    return ret;
}
