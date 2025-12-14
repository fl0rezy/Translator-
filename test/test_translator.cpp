#include "gtest.h"
#include "translator.h"

TEST(test, add)
{
    Translator a;
    EXPECT_EQ(a.calculate("3+4"), 7.0);
}

TEST(test, sub)
{
    Translator a;
    EXPECT_EQ(a.calculate("4-3"), 1.0);
}

TEST(test, mul)
{
    Translator a;
    EXPECT_EQ(a.calculate("4*3"), 12.0);
}

TEST(test, div)
{
    Translator a;
    EXPECT_EQ(a.calculate("12/3"), 4.0);
}

TEST(test, priority)
{
    Translator a;
    EXPECT_EQ(a.calculate("10-2*3"), 4.0);
}

TEST(test, skobki)
{
    Translator a;
    EXPECT_EQ(a.calculate("(10-2)*5"), 40.0);
}

TEST(test, veshestvenie)
{
    Translator a;
    EXPECT_EQ(a.calculate("10.5-2.75*2"), 5.0);
}

TEST(test, div_zero1)
{
    Translator a;
    EXPECT_ANY_THROW(a.calculate("4/0"));
    EXPECT_ANY_THROW(a.calculate("4/(10-10)"));
}

TEST(test, negative)
{
    Translator a;
    EXPECT_EQ(a.calculate("5-10"), -5.0);
    EXPECT_EQ(a.calculate("10+-5"), 5.0);
    EXPECT_EQ(a.calculate("2.5*-2"), -5.0);
    EXPECT_EQ(a.calculate("2.5*(-2)"), -5.0);
    EXPECT_EQ(a.calculate("-10-5"), -15.0);
}

TEST(test, operators)
{
    Translator a;
    EXPECT_ANY_THROW(a.calculate("2 +* 3"));
    EXPECT_ANY_THROW(a.calculate("*"));
    EXPECT_ANY_THROW(a.calculate("2 + 3*"));
    EXPECT_ANY_THROW(a.calculate("2 +"));
    EXPECT_ANY_THROW(a.calculate("+"));
    EXPECT_ANY_THROW(a.calculate("/"));
    EXPECT_ANY_THROW(a.calculate("*"));
    EXPECT_ANY_THROW(a.calculate("--5"));
    EXPECT_ANY_THROW(a.calculate("5-"));

}

TEST(test, skobka)
{
    Translator a;
    EXPECT_ANY_THROW(a.calculate("(2+1*(3-5)"));
    EXPECT_ANY_THROW(a.calculate("2+1)*(3-5)"));
    EXPECT_EQ(a.calculate("((3+4)*2-5)/3"), 3.0);
    EXPECT_EQ(a.calculate("10/(2+3)*4-1"), 7.0);
}

TEST(test, spaces) {
    Translator a;
    EXPECT_EQ(a.calculate(" 3 + 4 "), 7.0);
    EXPECT_EQ(a.calculate("3 + 4"), 7.0);
    EXPECT_EQ(a.calculate("( 10 - 2 ) * 5"), 40.0);
    EXPECT_EQ(a.calculate("10 - 2 * 3"), 4.0);
    EXPECT_ANY_THROW(a.calculate("1 0+5"));
}

TEST(test, number)
{
    Translator a;
    EXPECT_ANY_THROW(a.calculate("1+1.2.3"));
    EXPECT_ANY_THROW(a.calculate("1..2"));
    EXPECT_ANY_THROW(a.calculate("1.."));
    EXPECT_ANY_THROW(a.calculate("..2"));
    EXPECT_ANY_THROW(a.calculate("1+acf"));
    EXPECT_ANY_THROW(a.calculate("1@2"));
    EXPECT_ANY_THROW(a.calculate("1#2"));
    EXPECT_ANY_THROW(a.calculate("1.+2"));
    EXPECT_ANY_THROW(a.calculate("1+.2"));
    EXPECT_ANY_THROW(a.calculate(""));
    EXPECT_ANY_THROW(a.calculate("2."));
    EXPECT_ANY_THROW(a.calculate(".2"));
}

TEST(test, bolshie) {
    Translator a;
    EXPECT_EQ(a.calculate("1000000+2000000"), 3000000.0);
    EXPECT_NEAR(a.calculate("0.00001+0.00002"), 0.00003, 1e-15);
    EXPECT_EQ(a.calculate("0+0"), 0.0);
    EXPECT_EQ(a.calculate("1-1"), 0.0);
}