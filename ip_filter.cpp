#include <cassert>
#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <tuple>

#include "header/ip_filter.hpp"

// ("",  '.') -> [""]
// ("11", '.') -> ["11"]
// ("..", '.') -> ["", "", ""]
// ("11.", '.') -> ["11", ""]
// (".11", '.') -> ["", "11"]
// ("11.22", '.') -> ["11", "22"]

std::vector<std::string> split(const std::string &str, char d)
{
    std::vector<std::string> r;

    std::string::size_type start = 0;
    std::string::size_type stop = str.find_first_of(d);
    while(stop != std::string::npos)
    {
        r.push_back(str.substr(start, stop - start));

        start = stop + 1;
        stop = str.find_first_of(d, start);
    }

    r.push_back(str.substr(start));

    return r;
}

int main()
{
    try
    {   
        // Get ips
        std::vector<std::vector<std::string> > ip_pool;

        std::cin.clear();

        for(std::string line; std::getline(std::cin, line);)
        {
            std::vector<std::string> v = split(line, '\t');
            ip_pool.push_back(split(v.at(0), '.'));
        }

        // Convert to tuple
        std::vector<std::tuple<int, int, int, int>> data{};

        for (auto ip : ip_pool){
            data.push_back(std::make_tuple(stoi(ip[0]), stoi(ip[1]), stoi(ip[2]), stoi(ip[3])));
        }

        // Reverse lexicographically sort
        std::sort(data.begin(), data.end(), [](auto &x, auto &y){return x > y;});
        
        // Print sorted data
        auto print_ips = [](auto &data){
            for (auto ip : data){
                std::cout
                << std::get<0>(ip) << '.'
                << std::get<1>(ip) << '.'
                << std::get<2>(ip) << '.'
                << std::get<3>(ip) << std::endl;
            }
        };
        
        print_ips(data);

        // 222.173.235.246
        // 222.130.177.64
        // 222.82.198.61
        // ...
        // 1.70.44.170
        // 1.29.168.152
        // 1.1.234.8

        // TODO filter by first byte and output
        auto filter = [](auto &data, int byte1 = -1, int byte2 = -1, int byte3 = -1, int byte4 = -1) -> auto {
            std::vector<std::tuple<int, int, int, int>> res;
            auto eq = [](auto &b1, auto &b2) -> bool {if(b2+1){return b1 == b2;} return true;};
            for (auto ip : data){
                if (
                eq(std::get<0>(ip), byte1) and
                eq(std::get<1>(ip), byte2) and
                eq(std::get<2>(ip), byte3) and
                eq(std::get<3>(ip), byte4))
                    {res.push_back(ip);}
            }
            return res;
        };

        auto ip_1 = filter(data, 1);
        print_ips(ip_1);

        // 1.231.69.33
        // 1.87.203.225
        // 1.70.44.170
        // 1.29.168.152
        // 1.1.234.8

        // TODO filter by first and second bytes and output
        auto ip_2 = filter(data, 46, 70);
        print_ips(ip_2);

        // 46.70.225.39
        // 46.70.147.26
        // 46.70.113.73
        // 46.70.29.76

        // TODO filter by any byte and output
        auto filter_any = [](auto &data, int byte) -> auto {
            std::vector<std::tuple<int, int, int, int>> res;
            for (auto ip : data){
                if (
                std::get<0>(ip) == byte or
                std::get<1>(ip) == byte or
                std::get<2>(ip) == byte or
                std::get<3>(ip) == byte)
                    {res.push_back(ip);}
            }
            return res;
        };

        auto ip_3 = filter_any(data, 46);
        print_ips(ip_3);

        // 186.204.34.46
        // 186.46.222.194
        // 185.46.87.231
        // 185.46.86.132
        // 185.46.86.131
        // 185.46.86.131
        // 185.46.86.22
        // 185.46.85.204
        // 185.46.85.78
        // 68.46.218.208
        // 46.251.197.23
        // 46.223.254.56
        // 46.223.254.56
        // 46.182.19.219
        // 46.161.63.66
        // 46.161.61.51
        // 46.161.60.92
        // 46.161.60.35
        // 46.161.58.202
        // 46.161.56.241
        // 46.161.56.203
        // 46.161.56.174
        // 46.161.56.106
        // 46.161.56.106
        // 46.101.163.119
        // 46.101.127.145
        // 46.70.225.39
        // 46.70.147.26
        // 46.70.113.73
        // 46.70.29.76
        // 46.55.46.98
        // 46.49.43.85
        // 39.46.86.85
        // 5.189.203.46
    }
    catch(const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
