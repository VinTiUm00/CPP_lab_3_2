#include "gtest/gtest.h"
#include "ip_filter.hpp"

TEST(TestSplit, correctOutParts){
    std::vector<std::string> result {"23.240.215.189", "6", "0"};
    ASSERT_TRUE(split("23.240.215.189	6	0", '\t') == result);
}

TEST(TestSplit, correctIp){
    std::vector<std::string> result {"23", "240", "215", "189"};
    ASSERT_TRUE(split("23.240.215.189", '.') == result);

    result = {"123", "234", "121", "4"};
    ASSERT_TRUE(split("123.234.121.4", '.') == result);
}