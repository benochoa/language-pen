#include <inttypes.h>
#include <stdio.h>

#include "hello.h"

int main(void)
{
    int32_t a = 2;
    int32_t b = 3;
    int32_t sum = add_i32(a, b);

    printf("hello from the pen: %" PRId32 " + %" PRId32 " = %" PRId32 "\n",
           a, b, sum);

    return 0;
}
