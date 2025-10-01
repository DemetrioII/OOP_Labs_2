#include <gtest/gtest.h>
#include "../include/Octal.h"

TEST(test, test_sum)
{
    Octal result{'2','2','3'};

    Octal first{'1','1','1'};
    Octal second{'1', '1', '2'};

    ASSERT_TRUE(first.add(second).equals(result));
}

TEST(test, test_equals)
{
    Octal first{'1','2','3'};
    Octal second{'1','2','3'};
    ASSERT_TRUE(first.equals(second));
}

TEST(test, test_sub_1)
{
    Octal first{'1', '2', '3', '4'};
    Octal second{'1', '2', '3'};

    Octal result{'0', '0', '0', '4'};
    ASSERT_TRUE(first.sub(second).equals(result));
}

TEST(test, test_sub_2) 
{
    Octal first{'1', '2', '3', '4'};
    Octal second{'2', '1', '3', '4'};
    Octal result{'7', '0', '0', '0'};
    ASSERT_TRUE(first.sub(second).equals(result));
}

int main() {
    testing::InitGoogleTest();
    return RUN_ALL_TESTS();
}