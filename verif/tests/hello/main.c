#include "../common/sim_show.h"

int main() {
    // Signal test start
    sim_start();

    printf("Hello World!\n");

    int num = 100;
    printf("整数: %d\n", num);

    int a = 10, b = 20;
    printf("a = %d, b = %d\n", a, b);

    // Signal test completion and pass
    sim_pass();

    return 0;
}
