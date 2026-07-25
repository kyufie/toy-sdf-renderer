#include "helper.hpp"
#include <cfenv>
#include <cstdio>

char warped_box_func(struct vars &u);
char icosahedron_func(struct vars &u);
char blocky_world_func(struct vars &u);

int main(int argc, char **argv) {
    // feenableexcept(FE_INVALID | FE_DIVBYZERO | FE_OVERFLOW);

    puts("Results may vary depending on the terminal being used.");
    puts("1. Warped Box");
    puts("2. Icosahedron");
    puts("3. Blocky World (best viewed when zoomed out)");
    printf("Select: ");

    int sel;
    scanf("%d", &sel);

    switch (sel) {
    case 1:
        shader_loop(warped_box_func);
        break;
    case 2:
        shader_loop(icosahedron_func);
        break;
    case 3:
        shader_loop(blocky_world_func);
        break;
    default:
        printf("Invalid shader selection.\n");
        return 1;
    }

    return 0;
}
