#include "test_support.h"

int main()
{
    EGE_CHECK_EQ(ege::color_premultiply(EGEARGB(128, 200, 100, 50)), 0x80643219U);
    EGE_CHECK_EQ(ege::alphablend(EGERGB(0, 0, 255), EGEARGB(128, 255, 0, 0)), 0xff80007fU);
    return ege_test::finish("unit.color");
}
